#pragma once
#include <vector>
#include <deque>
#include <array>
#include "../entities/Character.hpp"
#include "../entities/Enemy.hpp"
#include "../entities/EnemyLineup.hpp"
#include "../entities/Combatant.hpp"
#include "ActionBar.hpp"

class EnemyLineup;
class CharacterLineup;

class Session {
private:
    CharacterLineup& characters;
    std::vector<std::unique_ptr<Enemy>> enemies;
    std::vector<std::unique_ptr<EnemyLineup>> waves;
    int skillPoints = 3;
    ActionBar actionBar;

    size_t waveNow = 0;
    int currentId = 0;


public:
    Session(CharacterLineup& characters_) 
        : characters(characters_) {
        
    }

    void startSession(int nwaves, int enemies);
    void displayActionBar();
    void modifySkillPoints(int points = 1);

    // Access for characters in session
    std::array<std::unique_ptr<Character>, 4>& getCharacters();

    // Access for enemies in session
    EnemyLineup* getWaveNow();
    std::vector<std::unique_ptr<EnemyLineup>>& getWaves();

    void setNextWave();
    ActionBar& getEntityActionBar();
    int& getSkillPoints();
};
