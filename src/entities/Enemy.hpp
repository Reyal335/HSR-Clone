#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Basic.hpp"
#include "CharacterEnums.hpp"
#include "Combatant.hpp"
#include "Passive.hpp"
#include "Skill.hpp"
#include "Status_Effect.hpp"
#include "Ult.hpp"
#include "../gameplay/BattleContext.hpp"

class BattleContext;

class Enemy : public Combatant {
protected:
    Element element;
    int breakBar;
    bool isBroken;

    // Enemy abilities
    std::unique_ptr<Passive> passive = nullptr;
    std::vector<std::unique_ptr<Skill>> skills;
    std::unique_ptr<Ult> ult;

    // Enemy buffs/debuffs
    std::vector<std::unique_ptr<StatusEffect>> status_effects;

public:
    Enemy(std::string id, std::string name, Element element_,
          int baseHealth, int baseAtk, int baseDef, int baseSpd,
          int baseCrit, int baseUltCharge)
        : Combatant(std::move(id), std::move(name), baseHealth, baseAtk, baseDef,
                    baseSpd, baseCrit, baseUltCharge),
          element(element_) {}

    void enemyTakeTurn();
    void reduceEnemyBreakBar(int breakAmount);
};
