#pragma once

#include <string>
#include "CharacterEnums.hpp"
#include "Ability.hpp"

struct BattleContext;
enum class AbilityType;

class Skill : public Ability{
private:
    int skillPoints;

public:
    Skill(std::string skillName, Element skillElement, Scope skillScope, std::string skillDescription, int skillPoints_)
        : Ability(skillName, skillElement, skillScope, skillDescription, AbilityType::Skill), skillPoints(std::move(skillPoints_)) {}

    virtual ~Skill() = default;
    virtual void useSkill(BattleContext& context) = 0;
};
