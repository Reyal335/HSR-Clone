#include "Tui.hpp"
#include <algorithm>
#include <cctype>
#include <clocale>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <streambuf>
#include <string>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <fcntl.h>
#include <io.h>
#endif

namespace tui {
namespace {

// Collects whatever the game writes to std::cout, split into lines, so it can
// be shown in the LOG panel instead of scribbling over the frame.
class LogBuf : public std::streambuf {
public:
    std::vector<std::string> lines;
    std::string pending;

protected:
    int_type overflow(int_type ch) override {
        if (!traits_type::eq_int_type(ch, traits_type::eof())) put(traits_type::to_char_type(ch));
        return traits_type::not_eof(ch);
    }

    std::streamsize xsputn(const char* s, std::streamsize n) override {
        for (std::streamsize i = 0; i < n; i++) put(s[i]);
        return n;
    }

private:
    void put(char c) {
        if (c == '\n') { commit(); return; }
        if (c == '\r') return;
        // Battle messages start with "> " but don't all end with a newline;
        // break there so consecutive messages don't run into each other.
        if (c == '>' && !pending.empty()) commit();
        pending += c;
    }

public:
    void commit() {
        while (!pending.empty() && pending.back() == ' ') pending.pop_back();
        if (!pending.empty()) lines.push_back(pending);
        pending.clear();
    }
};

notcurses* g_nc = nullptr;
LogBuf g_log;
std::streambuf* g_coutBuf = nullptr;

#ifdef _WIN32
// notcurses turns on VT input but leaves the console in line mode, so the
// terminal's reply to its startup query waits in the line buffer and the game
// shows a blank screen until Enter is pressed. Switch to raw input first.
HANDLE g_conin = INVALID_HANDLE_VALUE;
DWORD g_coninMode = 0;
bool g_coninSaved = false;

void rawConsoleInput() {
    // notcurses reads keys with read() on stdin. In the default text mode the C
    // runtime holds back a '\r' until the next character arrives (to check for
    // "\r\n"), so Enter would only register on the following key press.
    _setmode(_fileno(stdin), _O_BINARY);

    g_conin = GetStdHandle(STD_INPUT_HANDLE);
    if (g_conin == INVALID_HANDLE_VALUE || !GetConsoleMode(g_conin, &g_coninMode)) return;
    g_coninSaved = true;
    DWORD mode = g_coninMode;
    mode &= ~(ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT | ENABLE_QUICK_EDIT_MODE);
    mode |= ENABLE_VIRTUAL_TERMINAL_INPUT | ENABLE_EXTENDED_FLAGS;   // keeps Ctrl+C as a signal
    SetConsoleMode(g_conin, mode);
}

void restoreConsoleInput() {
    if (g_coninSaved) SetConsoleMode(g_conin, g_coninMode);
    g_coninSaved = false;
}
#endif

size_t utf8Len(unsigned char c) {
    if (c < 0x80) return 1;
    if ((c & 0xE0) == 0xC0) return 2;
    if ((c & 0xF0) == 0xE0) return 3;
    if ((c & 0xF8) == 0xF0) return 4;
    return 1;
}

// Walks `s` one codepoint at a time; `fn(bytes, cols)` returns false to stop.
// Control characters count as one column (they are drawn as spaces).
template <typename Fn>
void eachGlyph(std::string_view s, Fn fn) {
    size_t i = 0;
    while (i < s.size()) {
        size_t len = std::min(utf8Len(static_cast<unsigned char>(s[i])), s.size() - i);
        std::string glyph(s.substr(i, len));
        int cols = 1;
        if (static_cast<unsigned char>(glyph[0]) >= 0x20) {
            cols = ncstrwidth(glyph.c_str(), nullptr, nullptr);
            if (cols < 0) cols = 1;
        } else {
            glyph = " ";
        }
        if (!fn(glyph, cols)) return;
        i += len;
    }
}

// The longest prefix of `s` that fits in `cols` columns.
std::string fitCols(std::string_view s, int cols, int* used = nullptr) {
    std::string out;
    int w = 0;
    eachGlyph(s, [&](const std::string& g, int gw) {
        if (w + gw > cols) return false;
        out += g;
        w += gw;
        return true;
    });
    if (used) *used = w;
    return out;
}

} // namespace

// ---- Lifetime ---------------------------------------------------------------

void init() {
    if (g_nc) return;

    notcurses_options opts{};
    opts.flags = NCOPTION_SUPPRESS_BANNERS;
#ifdef _WIN32
    // The default "" locale on Windows is a legacy code page; notcurses needs UTF-8.
    std::setlocale(LC_ALL, ".UTF-8");
    opts.flags |= NCOPTION_INHIBIT_SETLOCALE;
    rawConsoleInput();
#endif

    g_nc = notcurses_core_init(&opts, nullptr);
    if (!g_nc) {
        std::fprintf(stderr, "Could not start notcurses. Run the game in a terminal "
                             "such as Windows Terminal.\n");
        std::exit(EXIT_FAILURE);
    }
    g_coutBuf = std::cout.rdbuf(&g_log);
}

void shutdown() {
    if (!g_nc) return;
    std::cout.rdbuf(g_coutBuf);
    notcurses_stop(g_nc);
    g_nc = nullptr;
#ifdef _WIN32
    restoreConsoleInput();
#endif
}

notcurses* nc() { return g_nc; }

void render() { notcurses_render(g_nc); }

uint32_t readKey() {
    ncinput ni{};
    for (;;) {
        uint32_t id = notcurses_get_blocking(g_nc, &ni);
        if (id == static_cast<uint32_t>(-1)) return id;
        if (ni.evtype == NCTYPE_RELEASE) continue;
        if (nckey_mouse_p(id)) continue;
        if (id == NCKEY_RESIZE) {
            // Picks up the new geometry so the next frame is drawn at the new size.
            notcurses_refresh(g_nc, nullptr, nullptr);
            return id;
        }
        // Some consoles deliver Ctrl+C as a key instead of a signal. The battle
        // loop has no exit of its own, so always leave a way out.
        if (ncinput_ctrl_p(&ni) && (id == 'c' || id == 'C')) {
            shutdown();
            std::exit(130);
        }
        if (id == '\r' || id == '\n') return NCKEY_ENTER;
        return id;
    }
}

std::vector<std::string> logLines() {
    std::vector<std::string> out = g_log.lines;
    if (!g_log.pending.empty()) out.push_back(g_log.pending);
    return out;
}

void logBreak() { g_log.commit(); }

size_t logCount() { return g_log.lines.size() + (g_log.pending.empty() ? 0 : 1); }

// ---- Text -------------------------------------------------------------------

int width(std::string_view s) {
    int w = 0;
    eachGlyph(s, [&](const std::string&, int gw) { w += gw; return true; });
    return w;
}

std::vector<std::string> wrap(std::string_view text, int cols) {
    std::vector<std::string> rows;
    if (cols <= 0) return rows;

    size_t start = 0;
    for (;;) {
        size_t nl = text.find('\n', start);
        std::string_view para = text.substr(start, nl == std::string_view::npos ? nl : nl - start);

        std::string line;
        int lineW = 0;
        size_t i = 0;
        while (i < para.size()) {
            while (i < para.size() && std::isspace(static_cast<unsigned char>(para[i]))) i++;
            size_t j = i;
            while (j < para.size() && !std::isspace(static_cast<unsigned char>(para[j]))) j++;
            if (j == i) break;

            std::string word(para.substr(i, j - i));
            int wordW = width(word);
            i = j;

            if (!line.empty() && lineW + 1 + wordW > cols) {
                rows.push_back(line);
                line.clear();
                lineW = 0;
            }
            // A word wider than the row is cut into row-sized pieces.
            while (line.empty() && wordW > cols) {
                std::string piece = fitCols(word, cols);
                if (piece.empty()) break;
                rows.push_back(piece);
                word.erase(0, piece.size());
                wordW = width(word);
            }
            if (!line.empty()) { line += ' '; lineW++; }
            line += word;
            lineW += wordW;
        }
        if (!line.empty()) rows.push_back(line);

        if (nl == std::string_view::npos) break;
        start = nl + 1;
    }
    return rows;
}

// ---- Canvas -----------------------------------------------------------------

Canvas::Canvas(ncplane* plane, Rect area, uint32_t bg) : plane_(plane), area_(area), bg_(bg) {}

Canvas Canvas::sub(int y, int x, int h, int w) const {
    y = std::clamp(y, 0, area_.h);
    x = std::clamp(x, 0, area_.w);
    h = std::clamp(h, 0, area_.h - y);
    w = std::clamp(w, 0, area_.w - x);
    return Canvas(plane_, Rect{area_.y + y, area_.x + x, h, w}, bg_);
}

void Canvas::fill(uint32_t bg) {
    bg_ = bg;
    for (int y = 0; y < area_.h; y++) fillRow(y, bg);
}

void Canvas::fillRow(int y, uint32_t bg) {
    if (y < 0 || y >= area_.h || area_.w <= 0) return;
    text(y, 0, std::string(area_.w, ' '), theme::TEXT, bg, NCSTYLE_NONE);
}

int Canvas::text(int y, int x, std::string_view s, uint32_t fg, uint16_t style) {
    return text(y, x, s, fg, bg_, style);
}

int Canvas::text(int y, int x, std::string_view s, uint32_t fg, uint32_t bg, uint16_t style) {
    if (y < 0 || y >= area_.h || x < 0 || x >= area_.w || s.empty()) return 0;

    int cols = 0;
    std::string out = fitCols(s, area_.w - x, &cols);
    if (out.empty()) return 0;

    ncplane_set_styles(plane_, style);
    ncplane_set_fg_rgb(plane_, fg);
    ncplane_set_bg_rgb(plane_, bg);
    ncplane_putstr_yx(plane_, area_.y + y, area_.x + x, out.c_str());
    ncplane_set_styles(plane_, NCSTYLE_NONE);
    return cols;
}

int Canvas::textRight(int y, int xEnd, std::string_view s, uint32_t fg, uint16_t style) {
    return text(y, std::max(0, xEnd - width(s)), s, fg, style);
}

int Canvas::textCenter(int y, std::string_view s, uint32_t fg, uint16_t style) {
    return text(y, std::max(0, (area_.w - width(s)) / 2), s, fg, style);
}

int Canvas::paragraph(int y, int x, int w, int maxRows, std::string_view s, uint32_t fg) {
    std::vector<std::string> rows = wrap(s, w);
    int n = std::min<int>(static_cast<int>(rows.size()), maxRows);
    for (int i = 0; i < n; i++) {
        std::string row = rows[i];
        if (i == n - 1 && n < static_cast<int>(rows.size())) row = fitCols(row, w - 1) + "…";
        text(y + i, x, row, fg);
    }
    return std::max(n, 0);
}

void Canvas::hline(int y, int x, int w, const char* glyph, uint32_t fg) {
    std::string run;
    for (int i = 0; i < w; i++) run += glyph;
    text(y, x, run, fg);
}

void Canvas::box(int y, int x, int h, int w, uint32_t fg) {
    if (h < 2 || w < 2) return;
    std::string mid;
    for (int i = 0; i < w - 2; i++) mid += "─";
    text(y, x, "┌" + mid + "┐", fg);
    for (int r = 1; r < h - 1; r++) {
        text(y + r, x, "│", fg);
        text(y + r, x + w - 1, "│", fg);
    }
    text(y + h - 1, x, "└" + mid + "┘", fg);
}

void Canvas::bar(int y, int x, int w, int cur, int max, uint32_t fill) {
    if (w <= 0) return;
    int filled = (max > 0) ? std::clamp(cur * w / max, 0, w) : 0;
    if (filled == 0 && cur > 0) filled = 1;   // never look empty while above zero
    hline(y, x, filled, "━", fill);
    hline(y, x + filled, w - filled, "━", theme::LINE);
}

// ---- Shared pieces ----------------------------------------------------------

Canvas panel(Canvas area, std::string_view title, std::string_view meta, uint32_t metaColor) {
    area.fill(theme::PANEL);
    int x = 2 + area.text(0, 2, "◆ ", theme::GOLD);
    area.text(0, x, title, theme::TEXT, NCSTYLE_BOLD);
    if (!meta.empty()) area.textRight(0, area.w() - 2, meta, metaColor);
    return area.sub(1, 2, area.h() - 1, area.w() - 4);
}

bool requireSize(Canvas& root, int h, int w) {
    if (root.h() >= h && root.w() >= w) return true;
    int y = std::max(0, root.h() / 2 - 1);
    root.textCenter(y, "Terminal too small", theme::GOLD, NCSTYLE_BOLD);
    root.textCenter(y + 1, "Need " + std::to_string(w) + " x " + std::to_string(h) +
                               ", have " + std::to_string(root.w()) + " x " +
                               std::to_string(root.h()), theme::MUTED);
    return false;
}

void hints(Canvas row, const std::vector<std::pair<std::string, std::string>>& keys,
           std::string_view right) {
    int x = 1;
    for (const auto& [key, action] : keys) {
        x += row.text(0, x, " " + key + " ", theme::TEXT, theme::CARD, NCSTYLE_BOLD);
        x += row.text(0, x, " " + action, theme::FAINT);
        x += 3;
    }
    if (!right.empty()) row.textRight(0, row.w() - 1, right, theme::FAINT);
}

// ---- Screen -----------------------------------------------------------------

Screen::Screen() {
    ncplane* stdplane = notcurses_stdplane(g_nc);
    unsigned rows = 0, cols = 0;
    ncplane_dim_yx(stdplane, &rows, &cols);

    ncplane_options opts{};
    opts.rows = rows;
    opts.cols = cols;
    opts.name = "screen";
    opts.resizecb = ncplane_resize_maximize;   // follow the terminal size
    plane_ = ncplane_create(stdplane, &opts);

    uint64_t channels = 0;
    ncchannels_set_fg_rgb(&channels, theme::TEXT);
    ncchannels_set_bg_rgb(&channels, theme::BG);
    ncplane_set_base(plane_, " ", 0, channels);
}

Screen::~Screen() { release(); }

Canvas Screen::begin() {
    ncplane_erase(plane_);
    unsigned rows = 0, cols = 0;
    ncplane_dim_yx(plane_, &rows, &cols);
    return Canvas(plane_, Rect{0, 0, static_cast<int>(rows), static_cast<int>(cols)}, theme::BG);
}

void Screen::release() {
    // After shutdown() notcurses has already freed every plane.
    if (plane_ && g_nc) ncplane_destroy(plane_);
    plane_ = nullptr;
}

} // namespace tui
