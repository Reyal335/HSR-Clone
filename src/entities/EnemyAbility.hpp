#pragma once

#include <string>
#include <utility>
#include "Ability.hpp"
#include "CharacterEnums.hpp"

struct BattleContext;

// Base for everything an enemy can do on its turn.
//
// Enemy abilities are their own branch, separate from the ally Basic/Skill/Ult
// classes, because enemies play by different rules:
//  - No Toughness reduction: only ally attacks wear down Toughness, so unlike
//    AllyAbility there's nothing here for it.
//  - No Skill Points and no CRIT.
//  - No Energy: an enemy's big move is gated by a wind-up (see EnemyUlt), not an
//    energy bar.
//  - Picked by the enemy's AI, not the player, so there's no basic/skill split:
//    an enemy just has a list of skills plus an optional ult.
//  - Getting hit charges the defender: every character this hits regenerates
//    energyToTarget Energy.
//
// target is from the player's point of view, like everywhere else:
// Target::ALLY means it hits the party, Target::ENEMY means it buffs enemies.
class EnemyAbility : public Ability {
protected:
    int energyToTarget;   // Energy each character hit by this ability regenerates

public:
    EnemyAbility(std::string name_, Element element_, Scope scope_, std::string description_,
                 AbilityType abilityType_, Target target_, int energyToTarget_)
        : Ability(std::move(name_), element_, scope_, std::move(description_), abilityType_, target_),
          energyToTarget(energyToTarget_) {}

    virtual ~EnemyAbility() = default;

    // The effect itself. battleContext.enemyCaster is the enemy using it.
    virtual void use(BattleContext& battleContext) = 0;

    int getEnergyToTarget() const {
        return energyToTarget;
    }
};
