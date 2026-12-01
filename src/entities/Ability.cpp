#include "Ability.hpp"
#include "CharacterEnums.hpp"
#include <string>

std::string Ability::getName() {
    return name;
}

Element Ability::getElement() {
    return element;
}

Scope Ability::getScope() {
    return scope;
}
