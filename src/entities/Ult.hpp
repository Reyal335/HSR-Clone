#pragma once

#include <string>
#include "CharacterEnums.hpp"
#include "Ability.hpp"

enum class AbilityType;

class Ult : public Ability {
private:    
    int charge;

public:
    Ult(std::string ultName, Element ultElement, Scope ultScope, std::string ultDescription, int ultCharge)
        : Ability(ultName, ultElement, ultScope, ultDescription, AbilityType::Ultimate), charge(std::move(ultCharge)) {}

    virtual ~Ult() = default;
    virtual void useUlt() = 0;
};
