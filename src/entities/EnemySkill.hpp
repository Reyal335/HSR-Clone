#pragma once

#include <string>
#include <utility>
#include "EnemyAbility.hpp"

// A regular enemy move, usable on any of the enemy's turns.
class EnemySkill : public EnemyAbility {
public:
    EnemySkill(std::string skillName, Element skillElement, Scope skillScope,
               std::string skillDescription, Target skillTarget, int energyToTarget_)
        : EnemyAbility(std::move(skillName), skillElement, skillScope, std::move(skillDescription),
                       AbilityType::EnemySkill, skillTarget, energyToTarget_) {}

    virtual ~EnemySkill() = default;
};
