#include "Menu.hpp"
#include <ncurses/curses.h>
#include <string>
#include <vector>
#include <algorithm>
#include <functional>
#include <clocale>
#include "../Game/StartGame.hpp"
#include "../Game/test/TestingEnvironment.hpp"
#include "../Color/StartColors.hpp"

struct MenuOption {
    std::string name;
    std::string description;
    std::function<void()> action;
};

void Menu::displayWin() {
    setlocale(LC_ALL, ".UTF-8");   // must come before initscr() so ncurses can draw UTF-8
    initscr();
    cbreak();
    noecho();
    curs_set(0);

    initializeColors();

    keypad(stdscr, TRUE);

    const int height = 10, mwidth = 15, dwidth = 50;
    WINDOW* menuwin = newwin(height, mwidth, 0, 0);
    WINDOW* descwin = newwin(height, dwidth, 0, 20);
    keypad(menuwin, TRUE);
    refresh();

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

    auto draw = [&](int highlight) {
        werase(menuwin);
        werase(descwin);
        box(menuwin, 0, 0);
        box(descwin, 0, 0);

        for (int i = 0; i < (int)options.size(); i++) {
            if (i == highlight) wattron(menuwin, A_REVERSE);
            mvwprintw(menuwin, i + 1, 1, "%s", options[i].name.c_str());
            wattroff(menuwin, A_REVERSE);
        }
        mvwprintw(descwin, 1, 1, "%s", options[highlight].description.c_str());

        wrefresh(menuwin);
        wrefresh(descwin);
    };

    int highlight = 0;
    while (running) {
        draw(highlight);
        int ch = wgetch(menuwin);
        switch (ch) {
            case KEY_UP:
                highlight = std::max(highlight - 1, 0);
                break;
            case KEY_DOWN:
                highlight = std::min(highlight + 1, (int)options.size() - 1);
                break;
            case '\n':
            case '\r':
            case KEY_ENTER:
                clear();
                refresh();               // wipe the screen for the next "screen"
                options[highlight].action();
                clear();
                refresh();               // game returned: clean up before redrawing menu
                break;
        }
    }

    delwin(menuwin);
    delwin(descwin);
    endwin();
}