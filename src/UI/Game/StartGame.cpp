#include "StartGame.hpp"
#include <ncurses/curses.h>
#include <vector>
#include <array>
#include <string>
#include <algorithm>

std::vector<std::string> characters = {
    "Stelle",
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

void selectCase(WINDOW* window, int ch, int& schoice, int& pchoice,
    int& shighlight, std::string& mode, bool& running, bool& selected) {
    switch(ch) {
        case KEY_DOWN:
            shighlight = std::min(shighlight + 1, (int)characters.size() - 1);
            break;
        case KEY_UP:
            shighlight = std::max(0, shighlight -1);
            break;
        case KEY_RIGHT:
            mode = "lineup";
            break;
        case '\n':
        case '\r':
        case KEY_ENTER:
            selected = true;
            schoice = shighlight;
            mode = "lineup";
            
            // game returned: clean up before redrawing menu
            break;
        case 27 :
        case 'q':
        case 'Q':
            running = false;   // return to the menu
            break;

    }
}

void poolCase(WINDOW* window, int ch, int& lhighlight, std::string& mode, 
    bool& running, std::array<std::string, 4>& lineup, std::string character) {
    switch (ch) {
        case KEY_DOWN:
            lhighlight = std::min(lhighlight + 1, (int)lineup.size() - 1);
            break;
        case KEY_UP:
            lhighlight = std::max(0, lhighlight -1);
            break;
        case KEY_RIGHT:
            mode = "lineup";
            break;
        case KEY_LEFT:
            mode = "select";
            break;
        case '\n':
        case '\r':
        case KEY_ENTER:
            lineup[lhighlight] = character;
            mode = "select";
            // game returned: clean up before redrawing menu
            break;
        case 'q':
        case 'Q':
            running = false;   // return to the menu
            break;
        // case KEY_UP / KEY_DOWN / '\n': handle selection here later
    }       
}

void StartGame::displayWin() {
    // Selected Characters
    std::array<std::string, 4> lineup = {"", "", "", ""};


    // Characters Pool Window
    const int pHeight = 13, pWidth = 30, pYstart = 0, pXstart = 40;
    WINDOW* poolwin = newwin(pHeight, pWidth, pYstart, pXstart);

    // Character Select Window
    const int sHeight = 19, sWidth = 40, sYstart = 0, sXstart = 0;
    WINDOW* selectwin = newwin(sHeight, sWidth, sYstart, sXstart);

    keypad(selectwin, TRUE);   // add this
    keypad(poolwin, TRUE);   // read input from the pool window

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

    
    refresh();



    bool running = true;

    while (running) {
        werase(poolwin);
        werase(selectwin);
        box(poolwin, 0, 0);
        box(selectwin, 0, 0);

        /*
            For Testing pruposes
        */
        mvprintw(0, 90, "%s", mode.c_str());

        mvwprintw(poolwin, 1, 1, "Character Pool");
        mvwprintw(selectwin, 1, 1, "Your Party");
        
        // Load characters in select window
        for (int i = 0; i < characters.size(); i++) {
            if (i == shighlight && (mode == "select" || selecting)) { wattron(selectwin, A_REVERSE);
                mvwprintw(selectwin, i + 3, 1, "%s", characters[i].c_str());
                wattroff(selectwin, A_REVERSE);
            } else mvwprintw(selectwin, i + 3, 1, "%s", characters[i].c_str());
        }
  
        // Load characters in lineup/pool window
        for (int i = 0; i < lineup.size(); i++) {
            if (i == lhighlight && mode == "lineup") {
                wattron(poolwin, A_REVERSE);
                if (lineup[i] == "") {
                    mvwprintw(poolwin, i + 3, 1, "[  ]");
                } else mvwprintw(poolwin, i + 3, 1, "%s", lineup[i].c_str());     
                wattroff(poolwin, A_REVERSE);           
            } else {
                if (lineup[i] == "") {
                    mvwprintw(poolwin, i + 3, 1, "[  ]");
                } else mvwprintw(poolwin, i + 3, 1, "%s", lineup[i].c_str());                    
            }
            
        }

        selectedCharacter = characters[schoice];
        
        if (selected) {
            mvwprintw(selectwin, sHeight - 3, 1, "Selected Character %s", selectedCharacter.c_str());
            mvwprintw(selectwin, pHeight - 2, 1, "Selected Character %s", selectedCharacter.c_str());
        }


        
        // REfresh poolwin
        mvwprintw(selectwin, sHeight - 2, 1, "Press q to go back");
        wrefresh(poolwin);
        wrefresh(selectwin);

        // runs another loop after wgetch
        if (mode == "select") {
            mvwprintw(selectwin, sHeight - 2, 1, "what thef uck");
            int ch = wgetch(selectwin);
            selectCase(selectwin, ch, schoice, pchoice, shighlight, mode, running, selected);
        } else {
            int ch = wgetch(poolwin);
            poolCase(poolwin, ch, lhighlight, mode, running, lineup, selectedCharacter);
        }

        // Refresh select window, ensure all latest printables are out
        wrefresh(selectwin);


    }

    delwin(poolwin);
    delwin(selectwin);
}

