#pragma once

#include <string>
#include <utility>
#include "Ability.hpp"
#include "CharacterEnums.hpp"

class Enemy;   // forward declaration only: including Enemy.hpp here creates an include cycle

// Base for everything a playable character can do: Basic, Skill and Ult.
//
// Adds what only allies have on top of the shared Ability core:
//  - Toughness reduction: ally attacks wear down an enemy's Toughness bar toward
//    Weakness Break. Enemy abilities never do this (see EnemyAbility).
//  - Skill Point cost/gain (spPrice: +1 for a Basic, -1 for a Skill).
//  - CRIT: enemies don't crit, so the crit roll lives here.
class AllyAbility : public Ability {
protected:
    int spPrice;
    // Toughness removed from the main target (the one under the cursor).
    int toughnessReduction;
    // Toughness removed from every other enemy hit: Blast neighbours, the rest
    // of an AoE, extra Bounce hits. 0 for single-target abilities.
    int splashToughnessReduction;

public:
    AllyAbility(std::string name_, Element element_, Scope scope_, std::string description_,
                AbilityType abilityType_, Target target_, int spPrice_,
                int toughnessReduction_, int splashToughnessReduction_)
        : Ability(std::move(name_), element_, scope_, std::move(description_), abilityType_, target_),
          spPrice(spPrice_),
          toughnessReduction(toughnessReduction_),
          splashToughnessReduction(splashToughnessReduction_) {}

    virtual ~AllyAbility() = default;

    int getSpPrice() const {
        return spPrice;
    }

    int getToughnessReduction() const {
        return toughnessReduction;
    }

    int getSplashToughnessReduction() const {
        return splashToughnessReduction;
    }

    int critEngine(double damage, double critChance, double critDmg);
};
