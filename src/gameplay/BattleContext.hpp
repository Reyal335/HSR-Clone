#pragma once
#include <vector>
#include <unordered_set>
#include "Cursor.hpp"
#include "../entities/Enemy.hpp"
#include "../entities/Character.hpp"
#include "../entities/EnemyLineup.hpp"

class Enemy;
class Character;
class EnemyLineup;

struct BattleContext {
    Character* caster;

    Character* primaryAllyTarget = nullptr;

    std::array<std::unique_ptr<Enemy>, 5>& allEnemies;
    std::array<std::unique_ptr<Character>, 4>& allAllies;

    std::unordered_set<int> Targets;

    // Set instead of caster when an enemy is the one acting
    Enemy* enemyCaster = nullptr;
    /**  Cursor - Goes 0-4, Default -> [2]
                     V
        []  [o]  ([O])  [o]  []
                        v  
        []  []  []  [o]  ([O]) **/

    // Loop through the set to inflict action on target
    /* For bounce abilities (targets only on one cursor but will target enemies at random based on bcecour)
        do target first and loop n times based on n bounces. check if vector on index i not a nullptr
        and otherwise inflict action*/
};

