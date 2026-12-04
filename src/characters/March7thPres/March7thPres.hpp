#pragma once

#include <string>
#include "../../entities/Character.hpp"

class March7thPres : public Character {
public:
    March7thPres(std::string id_);

    void characterTakeTurn();
};
