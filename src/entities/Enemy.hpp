#pragma once

#include <memory>
#include <string>
#include <vector>
#include <bitset>

#include "CharacterEnums.hpp"
#include "Combatant.hpp"
#include "EnemySkill.hpp"
#include "EnemyUlt.hpp"
#include "Passive.hpp"
#include "Status_Effect.hpp"
#include "../gameplay/BattleContext.hpp"

class BattleContext;
enum class EntityType;
enum class Element : std::size_t;

class Enemy : public Combatant {
protected:
    std::bitset<static_cast<std::size_t>(Element::Count)> EnemyWeakness;

    Element element;
    int baseToughness;
    int toughnessBar;
    bool isBroken;

    // Enemy abilities
    std::unique_ptr<Passive> passive = nullptr;
    std::vector<std::unique_ptr<EnemySkill>> skills;
    std::unique_ptr<EnemyUlt> ult;   // optional; most regular enemies have none

    // Enemy buffs/debuffs
    std::vector<std::unique_ptr<StatusEffect>> status_effects;

public:
    Enemy(std::string id, std::string name, std::vector<Element> elements,
          int baseHealth, int baseAtk, int baseDef, int baseSpd,
          int baseCrit, int baseUltCharge, int toughnessBar_)
        : Combatant(std::move(id), std::move(name), baseHealth, baseAtk, baseDef,
                    baseSpd, baseCrit, baseUltCharge),
            baseToughness(toughnessBar_) {
                for(const auto element : elements) {
                    EnemyWeakness.set(static_cast<std::size_t>(element), true);
                }
                eType = EntityType::Enemy;
          }

    void enemyTakeTurn();
    void reduceToughnessBar(int breakAmount);

    // Ability access. Which one to use each turn is the enemy AI's call (enemyTakeTurn).
    const std::vector<std::unique_ptr<EnemySkill>>& getSkills() const {
        return skills;
    }

    EnemySkill* getSkillInfo(size_t index) {
        return index < skills.size() ? skills[index].get() : nullptr;
    }

    EnemyUlt* getUltInfo() {
        return ult.get();
    }

    int getToughnessBar() {
        return toughnessBar;
    }

    int getMaxToughness() {
        return baseToughness;
    }

    void resetToughness() {
        toughnessBar = baseToughness;
    }

    void reduceToughness(int amount, Element element);

    void performSkill(size_t index, BattleContext& battleContext);

    // Spends this turn on the ult: starts or continues its wind-up, and fires it
    // once charged. Returns true on the turn it actually fires.
    bool performUlt(BattleContext& battleContext);
};
