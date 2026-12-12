#include "Enemy.hpp"

#include <iostream>

void Enemy::enemyTakeTurn() {
    std::cout << "do something";
}

void Enemy::reduceEnemyBreakBar(int breakAmount) {
    // TODO: proper modifiers
    breakBar -= breakAmount;
}