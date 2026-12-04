#pragma once
#include <vector>
#include <deque>
#include <array>
#include "../entities/Character.hpp"
#include "../entities/Enemy.hpp"
#include "../entities/EnemyLineup.hpp"
#include "../entities/Entity.hpp"
#include "ActionBar.hpp"

class EnemyLineup;
class CharacterLineup;
class Entity;

class Session {
private:
    CharacterLineup& characters;
    std::vector<std::unique_ptr<Enemy>> enemies;
    std::vector<std::unique_ptr<EnemyLineup>> waves;

    ActionBar actionBar;

    size_t waveNow = 0;
    int currentId = 0;


public:
    Session(CharacterLineup& characters_) 
        : characters(characters_) {
        
    }

    void startSession(int nwaves, int enemies);
    void displayActionBar();

    std::array<std::unique_ptr<Character>, 4>& getCharacters();
    std::vector<std::unique_ptr<EnemyLineup>>& getWaves();
    EnemyLineup* getWaveNow();
    void setNextWave();
    const std::deque<Entity*>& getEntityActionBar();
};
