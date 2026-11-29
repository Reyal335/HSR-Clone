#include "StartGame.hpp"
#include <ncurses/curses.h>
#include <vector>
#include <array>
#include <string>

std::vector<std::string> characters = {
    "Stelle",
    "March 7th",
    "Dan Heng",
    "Natasha",
    "Gepard"
};

void StartGame::displayWin() {
    // Selected Characters
    std::array<std::string, 4> charSelect = {"", "", "", ""};

    // Characters Pool Window
    const int pHeight = 10, pWidth = 30, pYstart = 0, pXstart = 0;
    WINDOW* poolwin = newwin(pHeight, pWidth, pYstart, pXstart);

    // Character Select Window
    const int sHeight = 10, sWidth = 40, sYstart = 0, sXstart = 40;
    WINDOW* selectwin = newwin(sHeight, sWidth, sYstart, sXstart);

    keypad(poolwin, TRUE);   // read input from the pool window

    bool running = true;
    while (running) {
        werase(poolwin);
        werase(selectwin);
        box(poolwin, 0, 0);
        box(selectwin, 0, 0);

        mvwprintw(poolwin, 1, 1, "Character Pool");
        mvwprintw(selectwin, 1, 1, "Your Party");
        
        // Load characters in selected window
        for (auto& selected : charSelect) {

        }

        mvwprintw(selectwin, sHeight - 2, 1, "Press q to go back");

        wrefresh(poolwin);
        wrefresh(selectwin);

        // runs another loop after wgetch
        int ch = wgetch(poolwin);
        switch (ch) {
            case 'q':
            case 'Q':
                running = false;   // return to the menu
                break;
            // case KEY_UP / KEY_DOWN / '\n': handle selection here later
        }
    }

    delwin(poolwin);
    delwin(selectwin);
}