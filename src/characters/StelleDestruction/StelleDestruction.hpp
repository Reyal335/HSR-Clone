#pragma once

#include <string>
#include "../../entities/Character.hpp"

class StelleDestruction : public Character {
public:
    StelleDestruction(std::string id_);

    void characterTakeTurn();
};
