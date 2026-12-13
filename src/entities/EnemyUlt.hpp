#pragma once

#include <algorithm>
#include <string>
#include <utility>
#include "EnemyAbility.hpp"

// An enemy's signature move. Unlike an ally Ultimate there's no Energy: the move
// is telegraphed instead. The enemy spends chargeTurns of its own turns winding
// up (the player sees it coming and can shield, or kill it first), then fires on
// the turn after that. chargeTurns = 0 fires on the turn it's chosen.
//
// Turn flow (Enemy::performUlt drives this):
//   idle --advanceCharge()--> charging (chargeTurns left) --...--> ready --use()--> idle
class EnemyUlt : public EnemyAbility {
protected:
    int chargeTurns;       // enemy turns spent winding up before it fires
    int chargeLeft = -1;   // -1 idle, >0 still charging, 0 fires this turn

public:
    EnemyUlt(std::string ultName, Element ultElement, Scope ultScope,
             std::string ultDescription, Target ultTarget, int energyToTarget_, int chargeTurns_)
        : EnemyAbility(std::move(ultName), ultElement, ultScope, std::move(ultDescription),
                       AbilityType::EnemyUltimate, ultTarget, energyToTarget_),
          chargeTurns(std::max(0, chargeTurns_)) {}

    virtual ~EnemyUlt() = default;

    // Spends one enemy turn on the wind-up, starting it if it hasn't started.
    // Returns true once the ult is fully charged and should fire this turn.
    bool advanceCharge() {
        chargeLeft = (chargeLeft < 0) ? chargeTurns : chargeLeft - 1;
        return chargeLeft <= 0;
    }

    // Back to idle: after firing, or if the wind-up is interrupted (e.g. Weakness Break).
    void resetCharge() {
        chargeLeft = -1;
    }

    // True while the enemy is locked into winding up; its next turn must continue the ult.
    bool isCharging() const {
        return chargeLeft > 0;
    }

    int getChargeLeft() const {
        return std::max(chargeLeft, 0);
    }

    int getChargeTurns() const {
        return chargeTurns;
    }
};
