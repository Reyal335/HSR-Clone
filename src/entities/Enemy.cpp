#include "Enemy.hpp"
#include <string>
#include <iostream>
#include <algorithm>
#include <unordered_map>

void Enemy::takeDamage(int damage) {
    health = std::clamp(health - damage, 0, maxHealth);
    std::cout << "Enemy took damage!" << health;
}

void Enemy::getHealth() const {
    // Health: ████████████████████ 163 hp
    std::cout << "Health: ";

    for (int i = 0; i < 20; i++) {
        std::cout << "█";
    }

    std::cout << " " << health;

}

void Enemy::heal(int heal) {
    health = std::clamp(health + heal, 0, maxHealth);
    std::cout << "Enemy healed " << heal << " hp";
}

int Enemy::getAtk() const {
    return atk;
}

std::string Enemy::getName() const {
    return name;
}

std::unordered_map<std::string, int> Enemy::getGameStats() {
    std::unordered_map<std::string, int> getGameStats;
    getGameStats["maxHealth"] = maxHealth;
    getGameStats["health"] = health;
    getGameStats["atk"] = atk;
    getGameStats["def"] = def;
    getGameStats["spd"] = spd;
    getGameStats["crit"] = crit;
    getGameStats["ultCharge"] = ultCharge;
    getGameStats["shield"] = shield;

    return getGameStats;
}

void Enemy::setGameStats() {
    maxHealth = baseHealth;
    health = baseHealth;
    atk = baseAtk;
    def = baseDef;
    spd = baseSpd;
    crit = baseCrit;
    ultCharge = baseUltCharge;
    shield = 0;
}

void Enemy::enemyTakeTurn() {
    std::cout << "do something";
}
