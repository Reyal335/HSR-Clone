#include "Combatant.hpp"

#include <algorithm>
#include <utility>
#include <random>

Combatant::Combatant(std::string id, std::string name,
                     int baseHealth_, int baseAtk_, int baseDef_, int baseSpd_,
                     double baseCrit_, int baseUltCharge_)
    : Entity(std::move(id), std::move(name)),
      baseHealth(baseHealth_), baseAtk(baseAtk_), baseDef(baseDef_),
      baseSpd(baseSpd_), baseCrit(baseCrit_), baseUltCharge(baseUltCharge_) {
    resetCombatStats();
}

// For character end turn/resetting action value
void Combatant::setActionValue()
 {
    baseActionValue = distance/spd;
    actionLeft = baseActionValue;
 }

// What moves the action value
 // Modifies the Action left. when character is closing in the distance
void Combatant::calculateActionValue(double actionSteps) {
    actionLeft -= actionSteps;
 }

 // Sets the next action value (with spd buffs and debuffs)
void Combatant::endTurn() {
    // have what the baseActionValue is change per start of character run
    setActionValue();
}

void Combatant::updateSpd(int newSpd) {
    actionLeft = actionLeft * static_cast<double>(spd) / newSpd;
    spd = newSpd;
}

void Combatant::resetCombatStats() {
    maxHealth = baseHealth;
    health = baseHealth - 80;
    atk = baseAtk;
    def = baseDef;
    spd = baseSpd;
    crit = baseCrit;
    critDmg = baseCritDmg;
    ultCharge = baseUltCharge;
    shield = 0;
    alive = health > 0;
}

void Combatant::takeDamage(int damage) {
    if (damage <= 0 || !alive) return;

    damage = getDefMultiplier() * damage;
    // Shield Gate
    if (shield != 0) {
        shield = std::max(0, health - damage);
    }

    if (shield == 0) {
        health = std::max(0, health - damage);
        alive = health > 0;        
    }

}


double Combatant::getDefMultiplier() {
    return 1 - (def / (def + 200 + 10 * lvl));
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
double Combatant::getSpd() const { return spd; }
double Combatant::getCrit() const { return crit; }
double Combatant::getCritDmg() const { return critDmg; }
int Combatant::getShield() const { return shield; }
int Combatant::getUltCharge() const { return ultCharge; }
bool Combatant::isAlive() const { return alive; }

double Combatant::getActionLeft() const { return actionLeft; }
