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
#include "../gameplay/GameStructs.hpp"

class BattleContext;
enum class EntityType;

class Character : public Combatant {
protected:
    Path path;
    Element element;
    int level;

    // Character abilities
    std::unique_ptr<Basic> basic;
    std::unique_ptr<Passive> passive;
    std::unique_ptr<Skill> skill;
    std::unique_ptr<Ult> ult;

    // Character buffs/debuffs
    std::vector<std::unique_ptr<StatusEffect>> status_effects;

public:
    Character(std::string id, std::string name, Path path_, Element element_,
              int baseHealth, int baseAtk, int baseDef, int baseSpd,
              double baseCrit, int baseUltCharge)
        : Combatant(std::move(id), std::move(name), baseHealth, baseAtk, baseDef,
                    baseSpd, baseCrit, baseUltCharge),
          path(path_), element(element_) {
            eType = EntityType::Ally;
          }

    Element getElement() const;

    void performBasic(BattleContext& battleContext) {
        if (basic) basic->useBasic(battleContext);
    }

    Basic* getBasicInfo() {
        return basic.get();
    }

    void performSkill(BattleContext& battleContext) {
        if (skill) skill->useSkill(battleContext);
    }

    Skill* getSkillInfo() {
        return skill.get();
    }

    void addShield(shieldBuff shield);

    virtual ~Character() = default;
    virtual void characterTakeTurn();
};
