#pragma once

#include "../../entities/Character.hpp"

class Natasha : public Character {
public:
    Natasha(int id_);

    void characterTakeTurn() override;
};
