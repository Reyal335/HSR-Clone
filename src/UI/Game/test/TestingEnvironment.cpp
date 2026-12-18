#include "TestingEnvironment.hpp"
#include "../BattleUI.hpp"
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


// The battle itself is drawn by BattleUI; this file only drives the turns.
namespace {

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
enum class Target;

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

    int sp = session.getSkillPoints();

    bool running = true;
    Mode modeNow = Mode::NORMAL;

    // Enemy slot (0-4) the ^^^ marker sits under. Starts on the first occupied slot;
    // the A/D cursor keys will move it later.
    int cursor = 2;
    std::unordered_set<int> targets;
    targets.insert(1);
    std::unordered_set<int> allies;
    bool abilityInvoked = false;

    // loop each character turn, different from keybaord loops
    bool endTurn = false;
    // Action Bar
    auto& actionBar = session.getEntityActionBar();

    // Always first character first for testing

    auto combatant = actionBar.getQueue()[0];
    auto character = dynamic_cast<Character*>(combatant);
    auto enemy = dynamic_cast<Enemy*>(combatant);

    CombatantTurn turn;
    turn = (dynamic_cast<Character*>(combatant) != nullptr) ? CombatantTurn::ALLY
        : CombatantTurn::ENEMY;

    // If game is done
    bool gameDone = false;

    // Default to Basic when game start
    int abilityHighlight = 0; 
    AllyAbility* currentAbility;
    Target target;

    if (turn == CombatantTurn::ALLY) {
        currentAbility = character->getBasicInfo();
    } else {
        // TODO: Enemy CPU would pick which ability get cast
        currentAbility = character->getBasicInfo();
    }

    target = currentAbility->getTarget() == Target::ALLY ? Target::ALLY : Target::ENEMY;



    // Whole Game Process
    while (running) {
        /// Loop per character turn
        battleUI.battleWin(combatant, abilityHighlight, cursor, endTurn, currentAbility, targets, 
            allies, target, abilityInvoked, turn, session);
            
        // Continues or ends the game loop
        // Some check if there are still enemies left
        if (!gameDone) {
            // Loop the deque
            abilityInvoked = false;
            endTurn = false;          
            
            if (!session.setNextWave()) {
                gameDone = true;
                break;
            }

            // get the next character first
            // character->endTurn(int actionSteps)  
            auto recent = actionBar.getQueue().front();
            recent->endTurn();
            actionBar.getQueue().pop_front();
            auto next = actionBar.getQueue().front();
            actionBar.getQueue().push_front(recent);            
            actionBar.updateAV(next->getActionLeft());
            actionBar.sortCombatants();

            if (dynamic_cast<Character*>(next) != nullptr) {
                turn = CombatantTurn::ALLY;
                switch (abilityHighlight) {
                    case (0):
                        currentAbility = dynamic_cast<Character*>(next)->getBasicInfo();
                        break;
                    case (1):
                        currentAbility = dynamic_cast<Character*>(next)->getSkillInfo();
                        break;
                }
            } else {
                turn = CombatantTurn::ENEMY;
            }
            combatant = next;

            running = true;
        } else { running = false; }


        // Action Queue will happen here to assign next character
    }        

}
