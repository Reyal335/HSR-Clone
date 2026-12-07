#include "Combatant.hpp"

#include <algorithm>
#include <utility>

Combatant::Combatant(std::string id, std::string name,
                     int baseHealth_, int baseAtk_, int baseDef_, int baseSpd_,
                     int baseCrit_, int baseUltCharge_)
    : Entity(std::move(id), std::move(name)),
      baseHealth(baseHealth_), baseAtk(baseAtk_), baseDef(baseDef_),
      baseSpd(baseSpd_), baseCrit(baseCrit_), baseUltCharge(baseUltCharge_) {
    resetCombatStats();
}

void Combatant::resetCombatStats() {
    maxHealth = baseHealth;
    health = baseHealth;
    atk = baseAtk;
    def = baseDef;
    spd = baseSpd;
    crit = baseCrit;
    ultCharge = baseUltCharge;
    shield = 0;
    alive = health > 0;
}

void Combatant::takeDamage(int damage) {
    if (damage <= 0 || !alive) return;

    health = std::max(0, health - damage);
    alive = health > 0;
}

void Combatant::heal(int amount) {
    if (amount <= 0) return;

    health = std::min(maxHealth, health + amount);
    alive = health > 0;
}

int Combatant::getHealth() const { return health; }
int Combatant::getMaxHealth() const { return maxHealth; }
int Combatant::getAtk() const { return atk; }
int Combatant::getDef() const { return def; }
int Combatant::getSpd() const { return spd; }
int Combatant::getCrit() const { return crit; }
int Combatant::getShield() const { return shield; }
int Combatant::getUltCharge() const { return ultCharge; }
bool Combatant::isAlive() const { return alive; }
