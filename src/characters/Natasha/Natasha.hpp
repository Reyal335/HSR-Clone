#pragma once
#include <string>

#include "../../entities/Character.hpp"

class Natasha : public Character {
public:
    Natasha(std::string id_);

    void characterTakeTurn() override;
};
