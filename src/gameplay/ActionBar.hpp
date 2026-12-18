#pragma once
#include <deque>
#include <memory>
#include "../entities/Combatant.hpp"
#include "../entities/Character.hpp"
#include "../entities/Enemy.hpp"
#include "../entities/Combatant.hpp"

class Character;
class CharacterLineup;
class Enemy;
class Combatant;

class ActionBar {
private:
    std::deque<Combatant*> queue;

public:
    void loadQueue(std::array<std::unique_ptr<Character>, 4>& characters, 
        std::array<std::unique_ptr<Enemy>, 5>& enemies);

    void printQueue();

    std::deque<Combatant*>& getQueue();

    // Happens after every turn
    void sortCombatants();
    
    void removeDefeatedEnemies();

    // Happens Before sorting combatants
    void updateAV(double av);    
};
