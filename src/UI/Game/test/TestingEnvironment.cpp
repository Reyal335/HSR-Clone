#include "TestingEnvironment.hpp"
#include <ncurses/curses.h>
#include "../../../characters/Stelle/Stelle.hpp"
#include "../../../gameplay/Session.hpp"
#include <vector>
#include "../../../entities/Character.hpp"

// Game UI


void TestingEnvironment::displayWin() {
    // Characters Pool Window
    const int eHeight = 13, eWidth = 120, eYstart = 0, eXstart = 40;
    WINDOW* enemywin = newwin(eHeight, eWidth, eYstart, eXstart);

    // Character Select Window
    const int cHeight = 13, cWidth = 120, cYstart = eHeight + 2, cXstart = 40;
    WINDOW* characterwin = newwin(cHeight, cWidth, cYstart, cXstart);

    const int aHeight = 13, aWidth = 25, aYstart = 0, aXstart = 2;
    WINDOW* abilitywin = newwin(aHeight, aWidth, aYstart, aXstart);

    std::unique_ptr<Stelle> stelle = std::make_unique<Stelle>(1);

    std::vector<std::unique_ptr<Character>> roster;
    roster.push_back(std::move(stelle));

    Session session{std::move(roster)};
    session.startSession(1, 2);    

    bool running = true;


    auto draw = [&]() {
        werase(enemywin);
        werase(characterwin);
        werase(abilitywin);

        box(enemywin, 0, 0);
        box(characterwin, 0, 0);
        box(abilitywin, 0, 0);

        const auto& characters = session.getCharacters();
        const auto& waves = session.getWaves();
        const auto& entityActionBar = session.getEntityActionBar();
        // Display Characters 

        int cIndent = 8;
        int eIndent = 8;
        mvwprintw(enemywin, 1, 8, "Go fuck yourself");
        for (int i = 0; i < characters.size(); i++) {
            
            mvwprintw(characterwin, 3, cIndent, "%s", characters[i]->getName().c_str());
            cIndent += 20;
        }
        // Display Waves
        // A vector of Enemy Lineup (class where we need to call getLineup)
        // Only one enemy lineup per wave with be shown in a given amount of time
        const auto& currentWave = waves[0]->getLineup();
        for(int i = 0; i < currentWave.max_size(); i++) {
            if (currentWave[i]) {
                mvwprintw(enemywin, 3, eIndent, "%s", currentWave[i]->getName().c_str());
            } else {
                mvwprintw(enemywin, 3, eIndent, "[    ]");
            }
            eIndent += 20;
        }

        // Display Acttion Bar
        for (int i = 0; i < entityActionBar.size(); i++) {
            if (auto* character = dynamic_cast<Character*>(entityActionBar[i])) {
                int pair = character ? static_cast<int>(character->getElement()) + 1 : 0;
                wattron(abilitywin, COLOR_PAIR(pair));
                mvwprintw(abilitywin, i + 1, 1, "%s", entityActionBar[i]->getName().c_str());
                wattroff(abilitywin, COLOR_PAIR(pair));
            } else {
                mvwprintw(abilitywin, i + 1, 1, "%s", entityActionBar[i]->getName().c_str());
            }
            
        }

        wrefresh(enemywin);
        wrefresh(characterwin);
        wrefresh(abilitywin);
    };
    while (running) {
        draw();        

        int ch = getch();
    }


    delwin(enemywin);
    delwin(characterwin);
    delwin(abilitywin);
}