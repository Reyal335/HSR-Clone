#include "../../../entities/Skill.hpp"
#include <string>
#include <memory>
#include <iostream>
#include "../../../entities/Enemy.hpp"
#include "../../../gameplay/BattleContext.hpp"
#include "../../../entities/CharacterEnums.hpp"


class Skill;
enum class Element;
class BattleContext;
enum class Scope;

class ThePowerOfCuteness : public Skill {
public:
    ThePowerOfCuteness() : Skill(
        "Frigid Cold Arrow", 
        Element::Ice, 
        Scope::Single,
        "Provides a single ally with a Shield that can absorb DMG equal to 38%—60.8% of March 7th's DEF plus 190—845.5 for 3 turn(s). If the ally's current HP percentage is 30% or higher, greatly increases the chance of enemies attacking that ally.",
        1
    ) {}
    void useSkill(BattleContext& battleContext) override {

        std::cout << "March 7th used Frigid Cold Arrow, Dealing ice damage to " << battleContext.currentTarget->getName(); 
    };
};

std::unique_ptr<Skill> createMarchSkill() {
    return std::make_unique<ThePowerOfCuteness>();
}