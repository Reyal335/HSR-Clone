#pragma once
#include <algorithm>

#include "CharacterEnums.hpp"
#include "Entity.hpp"

enum class EntityType;

// Shared battle state for anything that can participate in combat.
class Combatant : public Entity {
protected:
    // Template values used to reset a combatant at the start of a battle.
    int baseHealth;
    int baseAtk;
    int baseDef;
    int baseSpd;
    double baseCrit;
    double baseCritDmg = 0.5;
    int baseUltCharge;

    // Mutable values for the current battle.
    int maxHealth;
    int health;
    int atk;
    int def;
    int lvl;
    double spd;
    double crit;
    double critDmg;
    int shield;
    int ultCharge;
    bool alive;

    // Gametime non user-facing stats
    int distance = 10000;
    double baseActionValue;
    double actionLeft;

    // Ally / Enemy / Memosprite
    EntityType eType;

    Combatant(std::string id, std::string name,
              int baseHealth, int baseAtk, int baseDef, int baseSpd,
              double baseCrit, int baseUltCharge);

public:
    void resetCombatStats();
    void setActionValue();
    void calculateActionValue(double actionSteps);
    void updateSpd(int newSpd);
    void endTurn();
    void takeDamage(int damage);
    void heal(int amount);

    int getHealth() const;
    int getMaxHealth() const;
    int getAtk() const;
    int getDef() const;
    double getSpd() const;
    double getCrit() const;
    double getCritDmg() const;
    double getDefMultiplier();
    int getShield() const;
    int getUltCharge() const;
    bool isAlive() const;

    double getActionLeft() const;
};
