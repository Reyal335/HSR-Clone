#include "Session.hpp"
#include "ActionBar.hpp"
#include "../entities/EnemyLineup.hpp"
#include "../entities/CharacterLineup.hpp"
#include "../enemies/VoidReaver/VoidReaver.hpp"
#include <utility>
#include <vector>
#include <deque>
#include <memory>
#include <algorithm>
#include "../helpers/random_id.hpp"

class EnemyLineup;
class ActionBar;

// Gameplay Loop
void Session::startSession(int nwaves, int nenemies) {
    for (auto& character : characters.getLineup()) {
        character->setActionValue();
    }
    // Create enemy lineup
    for (int i = 1; i <= nwaves; i++) {
        std::unique_ptr<EnemyLineup> enemyLineup = std::make_unique<EnemyLineup>();
        for (int e = 0; e < nenemies; e++) {
            std::unique_ptr<VoidReaver> voidReaver = std::make_unique<VoidReaver>(generate_short_id(8));
            voidReaver->setActionValue();
            voidReaver->resetToughness();
            enemyLineup->placeEnemy(std::move(voidReaver));
        }
        waves.push_back(std::move(enemyLineup));
    }

    // Create Entity Lineup
    

    // Gameplay loop of session
    for (auto& wave : waves) {
        actionBar.loadQueue(characters.getLineup(), wave->getLineup());
        // Loops until enemy count is 0 for each wave
        // while (wave->getCount() != 0) {

        // }

        // wave->displayLineup();
        
    }

    /* For starting session get action value of first one
        and subract it from the others*/
    actionBar.sortCombatants();
    // AV to subtract    
    double av = actionBar.getQueue()[0]->getActionLeft();
    actionBar.updateAV(av);
    actionBar.sortCombatants();
}

void Session::modifySkillPoints(int points_) {
    skillPoints = std::clamp((skillPoints + points_), 0, 5);
}

std::array<std::unique_ptr<Character>, 4>& Session::getCharacters() {
    return characters.getLineup();
};
std::vector<std::unique_ptr<EnemyLineup>>& Session::getWaves() {
    return waves;
};

EnemyLineup* Session::getWaveNow() {
    return waves[waveNow].get();
}

// Session.cpp: returns false when there are no waves left
bool Session::setNextWave() {
    actionBar.removeDefeatedEnemies();      // must come before waveClear()
    if (!getWaveNow()->waveClear()) return true;
    if (waveNow + 1 >= waves.size()) return false;
    waveNow++;
    return true;
}

ActionBar& Session::getEntityActionBar() {
    return actionBar;
};

int& Session::getSkillPoints() {
    return skillPoints;
}