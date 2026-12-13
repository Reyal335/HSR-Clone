#include "Enemy.hpp"
#include "CharacterEnums.hpp"

#include <iostream>

enum class Element : std::size_t;

void Enemy::enemyTakeTurn() {
    std::cout << "do something";
}

void Enemy::reduceToughness(int breakAmount, Element element) {
    if (breakAmount <= 0 || !EnemyWeakness.test(static_cast<size_t>(element))) return;
    toughnessBar = breakAmount >= toughnessBar ? 0 : toughnessBar - breakAmount;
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
