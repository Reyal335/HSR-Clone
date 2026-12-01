#pragma once

#include "../../entities/Character.hpp"

class Stelle : public Character {
public:
    Stelle(int id_);

    void characterTakeTurn();
};
