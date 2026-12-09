#include "BattleUI.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <sstream>
#include <ncurses/curses.h>
#include <format>
#include "../../entities/CharacterEnums.hpp"
#include "../../entities/Combatant.hpp"
#include "../../helpers/magic_enum.hpp"
#include "../../entities/EnemyLineup.hpp"
#include "../Color/StartColors.hpp"

// Battle screen layout:
//
//  +- TURN ORDER -+-- ENEMIES -----------------------------+
//  |              |   slot 0..4: name / HP / TG / Weak / ▲   |
//  |              +-- PARTY -------------------------------+
//  |              |   name / HP / EN / [n] ULT               |
//  |              +-- ACTION ------------------------------+
//  |              |   [Q] Basic [E] Skill ...        SP: * * |
//  +--------------+----------------------------------------+
//
// The LOG panel isn't drawn yet; it will go in as one more window below PARTY.
namespace {
constexpr int ENEMY_SLOT_W = 16;   // 5 enemy slots across the ENEMIES panel
constexpr int PARTY_SLOT_W = 20;   // up to 4 party members across the PARTY panel
constexpr int SLOT_X0      = 3;    // left padding inside the panels

// ---- Placeholder stats ------------------------------------------------------
constexpr int DEMO_ENERGY[4]  = {6, 10, 3, 0};
constexpr int DEMO_ENERGY_MAX = 10;
constexpr int DEMO_SP         = 3;
constexpr int MAX_SP          = 5;

// Cursor glyphs. UTF-8 strings, so draw them with mvwprintw/waddstr (not waddch).
constexpr const char* ALLY_CURSOR  = "►";
constexpr const char* ENEMY_CURSOR = "▲";

// Ally HP goes green -> yellow (half or less) -> red (quarter or less).
short allyHpColor(int cur, int max) {
    if (cur * 4 <= max) return BAR_HP_LOW;
    if (cur * 2 <= max) return BAR_HP_MID;
    return BAR_HP_HIGH;
}

// Draws "HP [████░░░░]" at (y, x), with the filled part in the given color pair.
void drawBar(WINDOW* win, int y, int x, const char* label, int cur, int max, int width,
             short color, const char* fill = "█") {
    int filled = (max > 0) ? (cur * width) / max : 0;
    mvwprintw(win, y, x, "%s [", label);
    for (int i = 0; i < width; i++) {
        if (i < filled) {
            wattron(win, COLOR_PAIR(color));
            waddstr(win, fill);
            wattroff(win, COLOR_PAIR(color));
        } else {
            wattron(win, A_DIM);
            waddstr(win, "░");
            wattroff(win, A_DIM);
        }
    }
    waddch(win, ']');
}

// Screen columns a UTF-8 string takes up (continuation bytes don't count).
int columns(const std::string& text) {
    int count = 0;
    for (unsigned char c : text) {
        if ((c & 0xC0) != 0x80) count++;
    }
    return count;
}

// Prints text starting at (y, x), breaking lines between words so it stays
// inside the window border.
void drawWrapped(WINDOW* win, int y, int x, const std::string& text) {
    const int width   = getmaxx(win) - x - 2;   // keep a gap before the right border
    const int lastRow = getmaxy(win) - 2;       // last row above the bottom border

    std::istringstream words(text);
    std::string word, line;
    while (y <= lastRow && words >> word) {
        if (!line.empty() && columns(line) + 1 + columns(word) > width) {
            mvwprintw(win, y++, x, "%s", line.c_str());
            line.clear();
        }
        if (!line.empty()) line += ' ';
        line += word;
    }
    if (y <= lastRow) mvwprintw(win, y, x, "%s", line.c_str());
}

// Clears a window, draws its border and puts the title in the top edge.
void drawPanel(WINDOW* win, const char* title) {
    werase(win);
    box(win, 0, 0);
    mvwprintw(win, 0, 2, " %s ", title);
}

enum class Mode {
    NORMAL,
    TARGETING,
};

enum class Panel {
    TURNORDER,
    ACTION
};

} // namespace

enum class CombatantTurn;


void BattleUI::battleWin(Combatant* entity, int& abilityHighlight, int& cursor, bool& endTurn, 
    Ability* ability, std::unordered_set<int>& targets, bool& abilityInvoked, CombatantTurn& turn) {

    keypad(actionwin, TRUE);   
    keypad(partywin, TRUE);   
    auto& currentWave = session.getWaveNow()->getLineup();
    auto character = dynamic_cast<Character*>(entity);
    auto enemy = dynamic_cast<Enemy*>(entity);
    auto& characters = session.getCharacters();

    // Action Bar
    auto& entityActionBar = session.getEntityActionBar();

    Combatant* active = entityActionBar.getQueue().empty() ? nullptr : entityActionBar.getQueue().front();

    auto draw = [&](Combatant* entity, int& abilityHighlight, int& cursor) {


        auto printCharacterName = [&](WINDOW* window, int y, int x, Character* pCharacter) {
                int pair = static_cast<int>(pCharacter->getElement()) + 1;
                wattron(window, COLOR_PAIR(pair));
                mvwprintw(window, y, 3, "%.17s", pCharacter->getName().c_str());
                wattroff(window, COLOR_PAIR(pair));
        };

        // ---- TURN ORDER ----
        drawPanel(turnwin, "TURN ORDER");
        for (int i = 0; i < (int)entityActionBar.getQueue().size(); i++) {
            int row = 2 + i * 2;
            if (row >= TOTAL_H - 1) break;
            auto* character = dynamic_cast<Character*>(entityActionBar.getQueue()[i]);
            mvwprintw(turnwin, row, 1, "%s", i == 0 ? ">" : " ");
            if (character) {
                printCharacterName(turnwin, row, 3, character);
                mvwprintw(turnwin, row, TURN_W - 5, "%s", std::format("{:.0f}", character->getActionLeft()).c_str());
            } else {
                mvwprintw(turnwin, row, 3, "%.17s", entityActionBar.getQueue()[i]->getName().c_str());
                mvwprintw(turnwin, row, TURN_W - 5, "%s", std::format("{:.0f}", entityActionBar.getQueue()[i]->getActionLeft()).c_str());
            }
            
        }

        // ---- ENEMIES ----
        drawPanel(enemywin, "ENEMIES");
        targets.clear();
        for (int i = 0; i < (int)currentWave.size(); i++) {
            if (!currentWave[i]) continue;   // empty slot, draw nothing

            int x = SLOT_X0 + i * ENEMY_SLOT_W;
            auto* waveEnemy = currentWave[i].get();
            mvwprintw(enemywin, 2, x, "%.15s", waveEnemy->getName().c_str());
            drawBar(enemywin, 3, x, "HP", waveEnemy->getHealth(), waveEnemy->getMaxHealth(), 10, BAR_ENEMY_HP);
            drawBar(enemywin, 4, x, "TG", 5, 10, 10, BAR_TOUGHNESS);   // TODO: real toughness
            mvwprintw(enemywin, 5, x, "Weak: PHY ICE"); // TODO: real weaknesses
            if (cursor == i && (ability->getScope() == Scope::Single || ability->getScope() == Scope::Bounce)) {
                targets.insert(i);
                mvwprintw(enemywin, 6, x + 6, "%s", ENEMY_CURSOR);
            } else if (ability->getScope() == Scope::Blast && (cursor - 1 <= i && cursor + 1 >= i)) {
                targets.insert(i);
                mvwprintw(enemywin, 6, x + 6, "%s", ENEMY_CURSOR);
            }
        }

        // ---- PARTY ----
        drawPanel(partywin, "PARTY");
        for (int i = 0; i < (int)characters.size() && i < 4; i++) {
            int x = SLOT_X0 + i * PARTY_SLOT_W;
            bool isActive = (active == characters[i].get());

            mvwprintw(partywin, 2, x, "%s", isActive ? ALLY_CURSOR : " ");
            int pair = static_cast<int>(characters[i]->getElement()) + 1;
            wattron(partywin, COLOR_PAIR(pair));
            mvwprintw(partywin, 2, x + 2, "%.15s", characters[i]->getName().c_str());
            wattroff(partywin, COLOR_PAIR(pair));

            drawBar(partywin, 3, x, "HP", characters[i]->getHealth(), characters[i]->getMaxHealth(), 10,
                    allyHpColor(characters[i]->getHealth(), characters[i]->getMaxHealth()));
            drawBar(partywin, 4, x, "EN", DEMO_ENERGY[i], DEMO_ENERGY_MAX, 10,
                    DEMO_ENERGY[i] >= DEMO_ENERGY_MAX ? BAR_ENERGY_FULL : BAR_ENERGY, "▓");   // TODO: real energy

            bool ultReady = DEMO_ENERGY[i] >= DEMO_ENERGY_MAX;
            mvwprintw(partywin, 6, x, "[%d] ULT %s", i + 1, ultReady ? "READY" : "--");
        }


        // ---- ACTION BAR ----
        drawPanel(actionwin, "ACTION");
        int buttonIndent = 2;
        if (turn == CombatantTurn::ALLY) {
            for(int i = 0; i < (int)buttons.size(); i++) {
                if (abilityHighlight == i) { wattron(actionwin, A_REVERSE);
                    mvwprintw(actionwin, 1, buttonIndent, "%s", std::get<0>(buttons[i]).c_str());
                    wattroff(actionwin, A_REVERSE);
                } else mvwprintw(actionwin, 1, buttonIndent, "%s", std::get<0>(buttons[i]).c_str());
                
                buttonIndent += 18;
            }            
        } else {
            mvwprintw(actionwin, 1, buttonIndent, "Enemy is taking turn");
        }

        
        auto abilityInformation = [&](WINDOW* window, int y, int x, AbilityType type) {
            switch (type) {
                case AbilityType::Basic:
                    mvwprintw(window, 3, 2, "%s", character->getBasicInfo()->getName().c_str());
                    drawWrapped(window, 5, 2, character->getBasicInfo()->getDescription());
                    break;
                case AbilityType::Skill:
                    mvwprintw(window, 3, 2, "%s", character->getSkillInfo()->getName().c_str());
                    drawWrapped(window, 5, 2, character->getSkillInfo()->getDescription());
                    break;
                case AbilityType::Ultimate:
                    // mvwprintw(window, 3, 2, "%s", character->getBasicInfo()["name"].c_str());
                    // mvwprintw(window, 5, 2, "%s", character->getBasicInfo()["description"].c_str());
                    break;
                case AbilityType::EnemyUltimate:
                    break;
            }
        };

        // ---- Description -----
        drawPanel(descwin, "INFORMATION");
        if (character) {
            printCharacterName(descwin, 1, 2, character);

            abilityInformation(descwin, 3, 2, std::get<1>(buttons[abilityHighlight]));
        } else {
            mvwprintw(descwin, 1, 2, "%s", enemy->getName().c_str());
        }
        // Loop through targets set 
        int initDescIndent = 2;

        for (const auto& target: targets) {
            std::string enemy = currentWave[target]->getName();
            std::string enemyId = currentWave[target]->getId();
            mvwprintw(descwin, TOTAL_H - initDescIndent, 2, "%s %s", enemy.c_str(), enemyId.c_str());
            initDescIndent++;
        }

        if (abilityInvoked) mvwprintw(descwin, TOTAL_H - 8, 2, "Ability Invoked");
        // mvwprintw(descwin, TOTAL_H - 2, 2, "%s", std::string(magic_enum::enum_name(ability.getAbilityType())).c_str());

        
        

        std::string sp = "SP: ";
        for (int i = 0; i < MAX_SP; i++) {
            sp += (i < DEMO_SP) ? '*' : '-';   // TODO: real skill points
            if (i < MAX_SP - 1) sp += ' ';
        }
        mvwprintw(actionwin, 1, MAIN_W - 2 - (int)sp.size(), "%s", sp.c_str());

        

        wrefresh(turnwin);
        wrefresh(enemywin);
        wrefresh(partywin);
        wrefresh(actionwin);
        wrefresh(descwin);
    };

    draw(entity, abilityHighlight, cursor);

    // Each character loop
    while (!endTurn) {
        int ch = wgetch(actionwin);

        // implement dedicated function characterChoice()
        switch(ch) {
            case KEY_RIGHT:
                cursor = std::min(cursor + 1, (int)currentWave.size() - 1);
                break;
            case KEY_LEFT:
                cursor = std::max(0, cursor - 1);
                break;
            case 'Q':
            case 'q':
                ability = character->getBasicInfo();
                abilityHighlight = 0;
                break;
            case 'E':
            case 'e':
                ability = character->getSkillInfo();
                abilityHighlight = 1;
                break;
            // The enter key pressed
            case '\n':
            case '\r':
            case KEY_ENTER:
                abilityInvoked = true;
                BattleContext battleContext = {
                    character,  nullptr, currentWave, characters, targets
                };
                switch (abilityHighlight) {
                    case 0:
                        character->performBasic(battleContext);
                        break;
                    case 1:
                        character->performSkill(battleContext);
                        break;
                }
                endTurn = true;
                break;               
        }
        draw(entity, abilityHighlight, cursor);
    }

}

void BattleUI::displayWin() {
    std::cout<< "do nothing";
}

void BattleUI::endWindow() {
    delwin(turnwin);
    delwin(enemywin);
    delwin(partywin);
    delwin(actionwin);
};
