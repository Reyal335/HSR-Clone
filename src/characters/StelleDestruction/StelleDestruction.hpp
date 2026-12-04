#pragma once

#include "../../entities/Character.hpp"

class StelleDestruction : public Character {
public:
    StelleDestruction(int id_);

    void characterTakeTurn();
};
