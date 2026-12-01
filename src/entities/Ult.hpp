#pragma once

#include <string>
#include "CharacterEnums.hpp"
#include "Ability.hpp"

class Ult : public Ability {
private:    
    int charge;

public:
    Ult(std::string ultName, Element ultElement, Scope ultScope, int ultCharge)
        : Ability(ultName, ultElement, ultScope), charge(std::move(ultCharge)) {}

    virtual ~Ult() = default;
    virtual void useUlt() = 0;
};
