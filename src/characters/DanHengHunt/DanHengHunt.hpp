#pragma once

#include "../../entities/Character.hpp"

class DanHengHunt : public Character {
public:
    DanHengHunt(int id_);

    void characterTakeTurn() override;
};
