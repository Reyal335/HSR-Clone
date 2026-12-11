#pragma once
#include <string>
#include "CharacterEnums.hpp"
#include "../helpers/magic_enum.hpp"

enum class Element;
enum class Scope;
enum class AbilityType;
enum class Target;

class Ability {
protected:
    std::string name;
    Element element;
    Scope scope;
    AbilityType abilityType;
    Target target;
    std::string description;
    int spPrice;
    // Bounces (For bounce skills). Defaults to 0 for non bounce skills;
    int extraBounce = 0;


public:
    Ability(std::string name_, Element element_, Scope scope_, 
        std::string description_, AbilityType abilityType_, Target target_, int spPrice_) 
    : name(name_), element(element_), scope(scope_), description(description_), 
    abilityType(abilityType_), target(target_), spPrice(spPrice_) {}

    virtual ~Ability() = default;

    std::string printElement() {
        return std::string(magic_enum::enum_name(element));
    };
    std::string printScope() {
        return std::string(magic_enum::enum_name(scope));
    };

    std::string getName() {
        return name;
    }

    std::string getDescription() {
        return description;
    }

    Element getElement() {
        return element;
    }

    Scope getScope() {
        return scope;
    }

    AbilityType getAbilityType() {
        return abilityType;
    }

    int getSpPrice() {
        return spPrice;
    }

    Target getTarget() {
        return target;
    }

    void setExtraBounce(int bounce) {
        extraBounce = bounce;
    }

    int critEngine(double damage, double critChance, double critDmg);
};