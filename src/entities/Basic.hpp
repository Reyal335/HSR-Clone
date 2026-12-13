#pragma once
#include <string>
#include <functional>
#include "CharacterEnums.hpp"
#include "AllyAbility.hpp"
#include "../helpers/magic_enum.hpp"

struct BattleContext;

class Ability;
class Enemy;
enum class Element : std::size_t;
enum class AbilityType;
enum class Target;

class Basic : public AllyAbility {
public:
    Basic(std::string basicName, Element basicElement, Scope basicScope, std::string basicDescription, Target basicTarget, int spPrice,
          int toughnessReduction, int splashToughnessReduction = 0)
        : AllyAbility(basicName, basicElement, basicScope, basicDescription, AbilityType::Basic, basicTarget, spPrice,
                      toughnessReduction, splashToughnessReduction) {}

    virtual ~Basic() = default;
    virtual void useBasic(BattleContext& battleContext) = 0;

    std::string getName() {
        return name;
    };
    std::string getElement() {
        return std::string(magic_enum::enum_name(element));
    };
};
