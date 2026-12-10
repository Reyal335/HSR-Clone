#pragma once

#include <string>
#include "CharacterEnums.hpp"
#include "Ability.hpp"

enum class AbilityType;
enum class Target;

class Ult : public Ability {
private:    
    int charge;

public:
    Ult(std::string ultName, Element ultElement, Scope ultScope, std::string ultDescription, int ultCharge, Target ultTarget, int spPrice)
        : Ability(ultName, ultElement, ultScope, ultDescription, AbilityType::Ultimate, ultTarget, spPrice), charge(std::move(ultCharge)) {}

    virtual ~Ult() = default;
    virtual void useUlt() = 0;
};
