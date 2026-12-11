#pragma once
#include <string>
#include <functional>
#include "CharacterEnums.hpp"
#include "Ability.hpp"
#include "../helpers/magic_enum.hpp"

struct BattleContext;

class Ability;
class Enemy;
enum class Element;
enum class AbilityType;
enum class Target;

class Basic : public Ability {
public:
    Basic(std::string basicName, Element basicElement, Scope basicScope, std::string basicDescription, Target basicTarget, int spPrice)
        : Ability(basicName, basicElement, basicScope, basicDescription, AbilityType::Basic, basicTarget, spPrice) {}

    virtual ~Basic() = default;
    virtual void useBasic(BattleContext& battleContext) = 0;

    std::string getName() {
        return name;
    };
    std::string getElement() {
        return std::string(magic_enum::enum_name(element));
    };
};
