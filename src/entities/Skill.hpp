#pragma once

#include <string>
#include "CharacterEnums.hpp"
#include "AllyAbility.hpp"

struct BattleContext;
enum class AbilityType;
enum class Target;

class Skill : public AllyAbility {
public:
    Skill(std::string skillName, Element skillElement, Scope skillScope, std::string skillDescription, int skillPoints_, Target skillTarget, int spPrice,
          int toughnessReduction, int splashToughnessReduction = 0)
        : AllyAbility(skillName, skillElement, skillScope, skillDescription, AbilityType::Skill, skillTarget, spPrice,
                      toughnessReduction, splashToughnessReduction) {}

    virtual ~Skill() = default;
    virtual void useSkill(BattleContext& context) = 0;
};
