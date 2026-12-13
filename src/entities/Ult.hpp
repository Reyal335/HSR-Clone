#pragma once

#include <string>
#include "CharacterEnums.hpp"
#include "AllyAbility.hpp"

enum class AbilityType;
enum class Target;

class Ult : public AllyAbility {
private:    
    int charge;

public:
    Ult(std::string ultName, Element ultElement, Scope ultScope, std::string ultDescription, int ultCharge, Target ultTarget, int spPrice,
        int toughnessReduction, int splashToughnessReduction = 0)
        : AllyAbility(ultName, ultElement, ultScope, ultDescription, AbilityType::Ultimate, ultTarget, spPrice,
                      toughnessReduction, splashToughnessReduction), charge(std::move(ultCharge)) {}

    virtual ~Ult() = default;
    virtual void useUlt() = 0;
};
