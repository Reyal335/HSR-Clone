#pragma once
#include <notcurses/notcurses.h>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>
#include "../Color/Theme.hpp"

// Thin layer over notcurses shared by every screen.
//
//  - init()/shutdown() own the single notcurses context (what initscr()/endwin()
//    used to do).
//  - While the TUI is up, std::cout is captured into a line log instead of
//    being written over the frame. The battle screen shows it in its LOG panel.
//  - Screen is a full-terminal plane that follows resizes; Canvas draws on a
//    clipped rectangle of it.
namespace tui {

void init();
void shutdown();
notcurses* nc();

// Pushes the frame to the terminal.
void render();

// Blocks for the next key press. Key releases are skipped, and '\r' / '\n' are
// reported as NCKEY_ENTER. A terminal resize comes back as NCKEY_RESIZE.
uint32_t readKey();

// Everything written to std::cout since init(), one entry per line. The last
// entry is the line still being written, if any.
std::vector<std::string> logLines();
size_t logCount();
// Ends the current log line, so the next output starts a line of its own.
void logBreak();

// Display columns a UTF-8 string takes up.
int width(std::string_view s);

// Splits text into rows of at most `width` columns, breaking between words.
std::vector<std::string> wrap(std::string_view text, int width);

struct Rect {
    int y = 0, x = 0, h = 0, w = 0;
};

class Canvas {
public:
    Canvas(ncplane* plane, Rect area, uint32_t bg);

    int h() const { return area_.h; }
    int w() const { return area_.w; }
    uint32_t bg() const { return bg_; }

    // A canvas for part of this one (local coordinates), clipped to it.
    Canvas sub(int y, int x, int h, int w) const;

    // Paints the whole canvas and makes `bg` its default background.
    void fill(uint32_t bg);
    void fillRow(int y, uint32_t bg);

    // Text at local (y, x), cut off at the canvas edge. Returns columns drawn.
    int text(int y, int x, std::string_view s, uint32_t fg, uint16_t style = NCSTYLE_NONE);
    int text(int y, int x, std::string_view s, uint32_t fg, uint32_t bg, uint16_t style);
    // Right-aligned so the last column lands on `xEnd - 1`.
    int textRight(int y, int xEnd, std::string_view s, uint32_t fg, uint16_t style = NCSTYLE_NONE);
    int textCenter(int y, std::string_view s, uint32_t fg, uint16_t style = NCSTYLE_NONE);

    // Word-wrapped text; returns the rows used (at most maxRows).
    int paragraph(int y, int x, int w, int maxRows, std::string_view s, uint32_t fg);

    void hline(int y, int x, int w, const char* glyph, uint32_t fg);
    // Thin box drawn on the canvas border of the given local rectangle.
    void box(int y, int x, int h, int w, uint32_t fg);
    // A one-row meter: `cur/max` of `w` cells in `fill`, the rest in the track colour.
    void bar(int y, int x, int w, int cur, int max, uint32_t fill);

private:
    ncplane* plane_;
    Rect area_;      // in plane coordinates
    uint32_t bg_;
};

// Draws a panel (body colour + "◆ TITLE   meta" header row) over the canvas
// and returns the content area under the header, inset two columns each side.
Canvas panel(Canvas area, std::string_view title, std::string_view meta = {},
             uint32_t metaColor = theme::MUTED);

// When the canvas is smaller than h x w, draws a "make the terminal bigger"
// notice over it and returns false.
bool requireSize(Canvas& root, int h, int w);

// The bottom key-hint row: pairs of {key, action}.
void hints(Canvas row, const std::vector<std::pair<std::string, std::string>>& keys,
           std::string_view right = {});

// An opaque plane that covers the terminal and resizes with it. Each screen
// owns one; a screen opened from another simply sits on top of it.
class Screen {
public:
    Screen();
    ~Screen();
    Screen(const Screen&) = delete;
    Screen& operator=(const Screen&) = delete;

    // Clears the plane and returns a canvas covering all of it.
    Canvas begin();
    void release();

private:
    ncplane* plane_ = nullptr;
};

} // namespace tui
