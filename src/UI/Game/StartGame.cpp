#include "StartGame.hpp"
#include <algorithm>
#include <array>
#include <string>
#include <vector>
#include "../Color/Theme.hpp"

std::vector<std::string> characters = {
    "StelleDestruction",
    "March 7th",
    "Dan Heng",
    "Natasha",
    "Gepard"
    // "Clara",
    // "Bronya",
    // "Himeko",
    // "Bailu",
    // "Welt",
    // "Yan Qing"
};

void selectCase(uint32_t ch, int& schoice, int& pchoice,
    int& shighlight, std::string& mode, bool& running, bool& selected) {
    switch(ch) {
        case NCKEY_DOWN:
            shighlight = std::min(shighlight + 1, (int)characters.size() - 1);
            break;
        case NCKEY_UP:
            shighlight = std::max(0, shighlight -1);
            break;
        case NCKEY_RIGHT:
            mode = "lineup";
            break;
        case NCKEY_ENTER:
            selected = true;
            schoice = shighlight;
            mode = "lineup";
            break;
        case NCKEY_ESC:
        case 'q':
        case 'Q':
            running = false;   // return to the menu
            break;
    }
}

void poolCase(uint32_t ch, int& lhighlight, std::string& mode,
    bool& running, std::array<std::string, 4>& lineup, std::string character) {
    switch (ch) {
        case NCKEY_DOWN:
            lhighlight = std::min(lhighlight + 1, (int)lineup.size() - 1);
            break;
        case NCKEY_UP:
            lhighlight = std::max(0, lhighlight -1);
            break;
        case NCKEY_RIGHT:
            mode = "lineup";
            break;
        case NCKEY_LEFT:
            mode = "select";
            break;
        case NCKEY_ENTER:
            lineup[lhighlight] = character;
            mode = "select";
            break;
        case 'q':
        case 'Q':
            running = false;   // return to the menu
            break;
    }
}

// Party select screen, centred:
//
//   ◆ ASSEMBLE YOUR PARTY
//     Pick a character, then the slot to put them in.
//
//   ◆ CHARACTERS                 ◆ YOUR PARTY
//    ▶ StelleDestruction          1  StelleDestruction
//      March 7th                  2  — empty —
//      ...                        ...
//                                 Placing  March 7th
void StartGame::displayWin() {
    // Selected Characters
    std::array<std::string, 4> lineup = {"", "", "", ""};

    // Cursor mode - switches from select and lineup
    std::string mode = "select";
    // Action if is selecting currently
    bool selecting = true;

    bool selected = false;

    // Highlight for select
    int shighlight = 0;
    // Highlight for lineup;
    int lhighlight = 0;

    // For actual selected
    int schoice = 0;

    // For pool choice
    int pchoice = 0;

    std::string selectedCharacter;

    tui::Screen screen;

    bool running = true;

    while (running) {
        selectedCharacter = characters[schoice];

        tui::Canvas root = screen.begin();

        constexpr int PANEL_W = 36, GAP = 2;
        const int panelH = std::max((int)characters.size(), (int)lineup.size() + 2) + 3;
        const int blockW = PANEL_W * 2 + GAP;
        const int blockH = 3 + panelH;

        if (tui::requireSize(root, blockH + 2, blockW + 2)) {
            const int y0 = std::max(0, (root.h() - 1 - blockH) / 2);
            const int x0 = std::max(0, (root.w() - blockW) / 2);
            const bool inSelect = (mode == "select");

            root.text(y0, x0, "◆ ", theme::GOLD);
            root.text(y0, x0 + 2, "ASSEMBLE YOUR PARTY", theme::TEXT, NCSTYLE_BOLD);
            root.text(y0 + 1, x0 + 2, "Pick a character, then the slot to put them in.",
                      theme::MUTED);

            // ---- Characters (the pool to pick from) ----
            tui::Canvas pool = tui::panel(root.sub(y0 + 3, x0, panelH, PANEL_W), "CHARACTERS",
                                          inSelect ? "picking" : "", theme::GOLD);
            for (int i = 0; i < (int)characters.size(); i++) {
                const int row = i + 1;
                if (i == shighlight && (mode == "select" || selecting)) {
                    // The pick stays marked while the cursor is over in the party list.
                    const uint32_t rowBg = inSelect ? theme::SELECT : theme::CARD;
                    pool.fillRow(row, rowBg);
                    pool.text(row, 1, "▶", inSelect ? theme::GOLD : theme::FAINT, rowBg, NCSTYLE_NONE);
                    pool.text(row, 3, characters[i], theme::TEXT, rowBg,
                              inSelect ? NCSTYLE_BOLD : NCSTYLE_NONE);
                } else {
                    pool.text(row, 3, characters[i], theme::MUTED);
                }
            }

            // ---- Your party (the four lineup slots) ----
            tui::Canvas party = tui::panel(root.sub(y0 + 3, x0 + PANEL_W + GAP, panelH, PANEL_W),
                                           "YOUR PARTY", inSelect ? "" : "placing", theme::GOLD);
            for (int i = 0; i < (int)lineup.size(); i++) {
                const int row = i + 1;
                const bool cursorHere = (i == lhighlight && mode == "lineup");
                const uint32_t rowBg = cursorHere ? theme::SELECT : party.bg();
                if (cursorHere) party.fillRow(row, rowBg);

                party.text(row, 1, std::to_string(i + 1), cursorHere ? theme::GOLD : theme::FAINT,
                           rowBg, NCSTYLE_BOLD);
                if (lineup[i] == "") {
                    party.text(row, 4, "— empty —", theme::FAINT, rowBg, NCSTYLE_ITALIC);
                } else {
                    party.text(row, 4, lineup[i], theme::TEXT, rowBg,
                               cursorHere ? NCSTYLE_BOLD : NCSTYLE_NONE);
                }
            }

            if (selected) {
                const int row = (int)lineup.size() + 2;
                party.text(row, 1, "Placing", theme::FAINT);
                party.text(row, 10, selectedCharacter, theme::GOLD, NCSTYLE_BOLD);
            }

            tui::Canvas hintRow = root.sub(root.h() - 1, 0, 1, root.w());
            if (inSelect) {
                tui::hints(hintRow, {{"↑↓", "choose"}, {"⏎", "pick"}, {"→", "party"}, {"q", "back"}},
                           "mode: " + mode);
            } else {
                tui::hints(hintRow, {{"↑↓", "slot"}, {"⏎", "place"}, {"←", "characters"}, {"q", "back"}},
                           "mode: " + mode);
            }
        }
        tui::render();

        uint32_t ch = tui::readKey();
        if (mode == "select") {
            selectCase(ch, schoice, pchoice, shighlight, mode, running, selected);
        } else {
            poolCase(ch, lhighlight, mode, running, lineup, selectedCharacter);
        }
    }
}
