#pragma once

#include <string>
#include "CharacterEnums.hpp"
#include "Ability.hpp"

struct BattleContext;

class Skill : public Ability{
private:
    int skillPoints;

public:
    Skill(std::string skillName, Element skillElement, Scope skillScope, int skillPoints_)
        : Ability(skillName, skillElement, skillScope), skillPoints(std::move(skillPoints_)) {}

    virtual ~Skill() = default;
    virtual void useSkill(BattleContext& context) = 0;
};
