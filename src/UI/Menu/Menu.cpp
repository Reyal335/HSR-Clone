#include "Menu.hpp"
#include <algorithm>
#include <cctype>
#include <functional>
#include <string>
#include <vector>
#include "../Game/StartGame.hpp"
#include "../Game/test/TestingEnvironment.hpp"
#include "../Color/Theme.hpp"

struct MenuOption {
    std::string name;
    std::string description;
    std::function<void()> action;
};

namespace {

std::string upper(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return s;
}

} // namespace

// Title screen, centred. Panels are filled blocks rather than boxes:
//
//   ◆ HSR-CLONE
//     Turn-based battles in the terminal
//
//   ◆ MENU                  ◆ START GAME
//    ▶ Start Game            Board the Astral Express and ...
//      Characters
//      ...                                           ⏎ select
void Menu::displayWin() {
    tui::init();

    bool running = true;

    std::vector<MenuOption> options = {
        {"Start Game",
         "Board the Astral Express and embark on your Trailblaze expedition.",
         [] { StartGame game; game.displayWin(); }},   // <- your game's entry point
        {"Characters", "Inspect your roster's Paths, Elements, and stats.", [] {}},
        {"Gacha",      "Spend Star Rail Passes to initiate a Warp.",        [] {}},
        {"Settings",   "Configure colors, text speed, and keybindings.",    [] {}},
        {"Test",
            "Run the test environment.",
            [] { TestingEnvironment test; test.displayWin(); }},
        {"Quit",       "Exit the game.",                                    [&] { running = false; }},
    };

    tui::Screen screen;

    auto draw = [&](int highlight) {
        tui::Canvas root = screen.begin();

        constexpr int LIST_W = 30, DESC_W = 52, GAP = 2;
        const int panelH = static_cast<int>(options.size()) + 3;
        const int blockW = LIST_W + GAP + DESC_W;
        const int blockH = 3 + panelH;
        if (!tui::requireSize(root, blockH + 2, blockW + 2)) return;

        const int y0 = std::max(0, (root.h() - 1 - blockH) / 2);
        const int x0 = std::max(0, (root.w() - blockW) / 2);

        // ---- Title ----
        root.text(y0, x0, "◆ ", theme::GOLD);
        root.text(y0, x0 + 2, "HSR-CLONE", theme::TEXT, NCSTYLE_BOLD);
        root.text(y0 + 1, x0 + 2, "Turn-based battles in the terminal", theme::MUTED);

        // ---- Options ----
        tui::Canvas list = tui::panel(root.sub(y0 + 3, x0, panelH, LIST_W), "MENU");
        for (int i = 0; i < static_cast<int>(options.size()); i++) {
            const int row = i + 1;
            if (i == highlight) {
                list.fillRow(row, theme::SELECT);
                list.text(row, 1, "▶", theme::GOLD, theme::SELECT, NCSTYLE_NONE);
                list.text(row, 3, options[i].name, theme::TEXT, theme::SELECT, NCSTYLE_BOLD);
            } else {
                list.text(row, 3, options[i].name, theme::MUTED);
            }
        }

        // ---- Description ----
        const MenuOption& option = options[highlight];
        tui::Canvas desc = tui::panel(root.sub(y0 + 3, x0 + LIST_W + GAP, panelH, DESC_W),
                                      upper(option.name));
        desc.paragraph(1, 0, desc.w(), desc.h() - 3, option.description, theme::TEXT);
        desc.textRight(desc.h() - 1, desc.w(), "⏎ select", theme::FAINT);

        tui::hints(root.sub(root.h() - 1, 0, 1, root.w()),
                   {{"↑↓", "navigate"}, {"⏎", "select"}});
    };

    int highlight = 0;
    while (running) {
        draw(highlight);
        tui::render();
        uint32_t ch = tui::readKey();
        switch (ch) {
            case NCKEY_UP:
                highlight = std::max(highlight - 1, 0);
                break;
            case NCKEY_DOWN:
                highlight = std::min(highlight + 1, (int)options.size() - 1);
                break;
            case NCKEY_ENTER:
                options[highlight].action();   // the next screen draws over this one
                break;
        }
    }

    screen.release();
    tui::shutdown();
}
