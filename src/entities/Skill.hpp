#pragma once

#include <string>
#include "CharacterEnums.hpp"
#include "Ability.hpp"

struct BattleContext;
enum class AbilityType;
enum class Target;

class Skill : public Ability{
public:
    Skill(std::string skillName, Element skillElement, Scope skillScope, std::string skillDescription, int skillPoints_, Target skillTarget, int spPrice)
        : Ability(skillName, skillElement, skillScope, skillDescription, AbilityType::Skill, skillTarget, spPrice) {}

    virtual ~Skill() = default;
    virtual void useSkill(BattleContext& context) = 0;
};
