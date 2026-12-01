#pragma once
#include <string>
#include "CharacterEnums.hpp"
#include "Ability.hpp"

struct BattleContext;

class Ability;
class Enemy;

class Basic : public Ability {
public:
    Basic(std::string basicName, Element basicElement, Scope basicScope)
        : Ability(basicName, basicElement, basicScope) {}

    virtual ~Basic() = default;
    virtual void useBasic(BattleContext& battleContext) = 0;

    std::string getName();
    std::string getElement();
    Scope getScope();
};
