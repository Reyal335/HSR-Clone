#include "Enemy.hpp"

#include <iostream>

void Enemy::enemyTakeTurn() {
    std::cout << "do something";
}

void Enemy::reduceToughnessBar(int breakAmount) {
    // TODO: proper modifiers
    toughnessBar -= breakAmount;
}

void Enemy::performSkill(size_t index, BattleContext& battleContext) {
    if (EnemySkill* s = getSkillInfo(index)) s->use(battleContext);
}

bool Enemy::performUlt(BattleContext& battleContext) {
    if (!ult) return false;
    if (!ult->advanceCharge()) return false;   // still winding up
    ult->use(battleContext);
    ult->resetCharge();
    return true;
}