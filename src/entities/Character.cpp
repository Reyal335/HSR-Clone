#include "Character.hpp"
#include <random>
#include "../gameplay/GameStructs.hpp"

#include <iostream>

Element Character::getElement() const {
    return element;
}

void Character::characterTakeTurn() {
    std::cout << "do something";
}

void Character::addShield(shieldBuff buff) {
    if (buff.amount > shield) {
        shield = buff.amount;
    };
}
