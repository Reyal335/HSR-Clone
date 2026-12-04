#pragma once

#include "../../entities/Character.hpp"

class March7thPres : public Character {
public:
    March7thPres(int id_);

    void characterTakeTurn();
};
