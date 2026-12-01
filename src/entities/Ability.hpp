#pragma once
#include <string>
#include "CharacterEnums.hpp"

enum class Scope;

class Ability {
private:
    std::string name;
    Element element;
    Scope scope;

public:
    Ability(std::string name_, Element element_, Scope scope_) 
    : name(name_), element(element_), scope(scope_) {}
    virtual ~Ability() = default;

    std::string getName();
    Element getElement();
    Scope getScope();
};