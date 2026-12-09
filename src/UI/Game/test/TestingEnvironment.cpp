#include "TestingEnvironment.hpp"
#include "../BattleUI.hpp"
#include <ncurses/curses.h>
#include "../../../characters/StelleDestruction/StelleDestruction.hpp"
#include "../../../characters/March7thPres/March7thPres.hpp"
#include "../../../characters/DanHengHunt/DanHengHunt.hpp"
#include "../../../characters/Natasha/Natasha.hpp"
#include "../../../gameplay/Session.hpp"
#include "../../../gameplay/BattleContext.hpp"
#include <string>
#include <sstream>
#include <unordered_set>
#include <tuple>
#include <vector>
#include "../../../entities/Combatant.hpp"
#include "../../../entities/Character.hpp"
#include "../../../entities/CharacterLineup.hpp"
#include "../../../entities/CharacterEnums.hpp"
#include "../../../helpers/random_id.hpp"


// Battle screen layout:
//
//  +- TURN ORDER -+-- ENEMIES -----------------------------+
//  |              |   slot 0..4: name / HP / TG / Weak / ^^^ |
//  |              +-- PARTY -------------------------------+
//  |              |   name / HP / EN / [n] ULT               |
//  |              +-- ACTION ------------------------------+
//  |              |   [Q] Basic [E] Skill ...        SP: * * |
//  +--------------+----------------------------------------+
//
// The LOG panel isn't drawn yet; it will go in as one more window below PARTY.
namespace {

constexpr int TURN_W   = 22;
constexpr int MAIN_W   = 84;
constexpr int ENEMY_H  = 9;
constexpr int PARTY_H  = 9;
constexpr int ACTION_H = 3;
constexpr int TOTAL_H  = ENEMY_H + PARTY_H + ACTION_H;

constexpr int ENEMY_SLOT_W = 16;   // 5 enemy slots across the ENEMIES panel
constexpr int PARTY_SLOT_W = 20;   // up to 4 party members across the PARTY panel
constexpr int SLOT_X0      = 3;    // left padding inside the panels

// ---- Placeholder stats ------------------------------------------------------
// TODO: replace once Character/Enemy expose max HP, energy, toughness and
// weaknesses. (Their getHealth() prints straight to std::cout, so it can't be
// called while ncurses owns the screen.)
constexpr int DEMO_ENERGY[4]  = {6, 10, 3, 0};
constexpr int DEMO_ENERGY_MAX = 10;
constexpr int DEMO_SP         = 3;
constexpr int MAX_SP          = 5;

// Draws "HP [####----]" at (y, x).
void drawBar(WINDOW* win, int y, int x, const char* label, int cur, int max, int width) {
    int filled = (max > 0) ? (cur * width) / max : 0;
    mvwprintw(win, y, x, "%s [", label);
    for (int i = 0; i < width; i++) {
        waddch(win, i < filled ? '#' : '-');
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

void TestingEnvironment::displayWin() {
    std::unique_ptr<StelleDestruction> stelle = std::make_unique<StelleDestruction>(generate_short_id());
    std::unique_ptr<March7thPres> march = std::make_unique<March7thPres>(generate_short_id());
    std::unique_ptr<DanHengHunt> danheng = std::make_unique<DanHengHunt>(generate_short_id());
    std::unique_ptr<Natasha> natasha = std::make_unique<Natasha>(generate_short_id());


    CharacterLineup lineup;                 // declared before session, so it outlives it
    lineup.placeAlly(std::move(stelle));
    lineup.placeAlly(std::move(march));
    lineup.placeAlly(std::move(danheng));
    lineup.placeAlly(std::move(natasha));
    

    /*
        Session properties
        std::vector<std::unique_ptr<Character>> characters;
        std::vector<std::unique_ptr<Enemy>> enemies;
        std::vector<std::unique_ptr<EnemyLineup>> waves;

        std::deque<Combatant*> entityActionBar;

        size_t waveNow = 0;
        int currentId = 0;
    
    */

    // Create Session
    Session session{lineup};
    session.startSession(1, 5);

    BattleUI battleUI{session};

    bool running = true;
    Mode modeNow = Mode::NORMAL;

    // Enemy slot (0-4) the ^^^ marker sits under. Starts on the first occupied slot;
    // the A/D cursor keys will move it later.
    int cursor = 2;
    std::unordered_set<int> targets;
    targets.insert(1);
    bool abilityInvoked = false;

    // loop each character turn, different from keybaord loops
    bool endTurn = false;
    // Action Bar
    auto& actionBar = session.getEntityActionBar();

    // Always first character first for testing

    auto combatant = actionBar.getQueue()[0];
    auto character = dynamic_cast<Character*>(combatant);

    CombatantTurn turn;
    turn = (dynamic_cast<Character*>(combatant) != nullptr) ? CombatantTurn::ALLY
        : CombatantTurn::ENEMY;

    // If game is done
    bool gameDone = false;

    // Default to Basic when game start
    int abilityHighlight = 0; 
    Basic* currentAbility;
    if (turn == CombatantTurn::ALLY) {
        currentAbility = character->getBasicInfo();
    }


    // Whole Game Process
    while (running) {
        /// Loop per character turn
        battleUI.battleWin(combatant, abilityHighlight, cursor, 
            endTurn, currentAbility, targets, abilityInvoked, turn);
            
        // Continues or ends the game loop
        // Some check if there are still enemies left
        if (!gameDone) {
            // Loop the deque
            abilityInvoked = false;
            abilityHighlight = 0;
            endTurn = false;          
            
            // get the next character first
            // character->endTurn(int actionSteps)  
            auto recent = actionBar.getQueue().front();
            recent->endTurn();
            actionBar.getQueue().pop_front();
            auto next = actionBar.getQueue().front();
            actionBar.getQueue().push_front(recent);            
            actionBar.updateAV(next->getActionLeft());
            actionBar.sortCombatants();

            combatant = next;

            running = true;
        } else { running = false; }


        // Action Queue will happen here to assign next character
    }        

}
