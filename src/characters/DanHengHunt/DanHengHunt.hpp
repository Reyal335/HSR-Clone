#pragma once

#include "../../entities/Character.hpp"
#include <string>

class DanHengHunt : public Character {
public:
    DanHengHunt(std::string id_);

    void characterTakeTurn() override;
};
