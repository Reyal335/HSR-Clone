#pragma once
#include <string>
#include <memory>
#include <unordered_map>
#include <vector>
#include <iostream>
#include "Skill.hpp"
#include "Basic.hpp"
#include "Passive.hpp"
#include "Ult.hpp"
#include "CharacterEnums.hpp"
#include "Status_Effect.hpp"
#include "../gameplay/BattleContext.hpp"
#include "Entity.hpp"

class BattleContext;
class Entity;

class Enemy : public Entity {
protected:
    std::string name;
    Element element;

    // UI display stats
    int baseHealth, baseAtk, baseDef, baseSpd, baseCrit, baseUltCharge;

    // Game time stats
    int maxHealth, health, atk, def, spd, crit, shield, ultCharge;
    
    // Enemy Abilities
    std::unique_ptr<Passive> passive = nullptr;
    std::vector<std::unique_ptr<Skill>> skills;
    std::unique_ptr<Ult> ult;   

    // Enemy Buffs/Debuffs
    std::vector<std::unique_ptr<StatusEffect>> status_effects;

public:
    Enemy(std::string id_, std::string name_, Element element_,
        int baseHealth_, int baseAtk_, int baseDef_, int baseSpd_, int baseCrit_, int baseUltCharge_) 
        : name(std::move(name_)), element(std::move(element_)),
            baseHealth(std::move(baseHealth_)), baseAtk(std::move(baseAtk_)), baseDef(std::move(baseDef_)),
            baseSpd(std::move(baseSpd_)), baseCrit(std::move(baseCrit_)), baseUltCharge(std::move(baseUltCharge_)), 
            Entity(id_, name_) {}

    
    void getHealth() const;
    int getAtk() const;


    std::string getName() const;

    std::unordered_map<std::string, int> getGameStats();
    void setGameStats();

    // Incoming actions
    void takeDamage(int damage);
    void heal(int heal);

    void enemyTakeTurn();

};