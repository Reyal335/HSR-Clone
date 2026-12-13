
#include "AllyAbility.hpp"
#include "Enemy.hpp"
#include <algorithm>
#include <random>

class Enemy;

int AllyAbility::critEngine(double damage, double critChance, double critDmg) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::bernoulli_distribution chance(std::clamp(critChance, 0.0, 1.0));

    if (!chance(gen)) return static_cast<int>(damage);

    return static_cast<int>(damage * (1.0 + critDmg));
}

