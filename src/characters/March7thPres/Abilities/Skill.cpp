#include "../../../entities/Skill.hpp"
#include <string>
#include <memory>
#include <iostream>
#include "../../../entities/Enemy.hpp"
#include "../../../entities/Character.hpp"
#include "../../../gameplay/BattleContext.hpp"
#include "../../../entities/CharacterEnums.hpp"
#include "../../../gameplay/GameStructs.hpp"


class Skill;
enum class Element : std::size_t;
class BattleContext;
enum class Scope;
enum class Target;

class ThePowerOfCuteness : public Skill {
public:
    ThePowerOfCuteness() : Skill(
        "The Power Of Cuteness", 
        Element::Ice, 
        Scope::Single,
        "Provides a single ally with a Shield that can absorb DMG equal to 38%—60.8% of March 7th's DEF plus 190—845.5 for 3 turn(s). If the ally's current HP percentage is 30% or higher, greatly increases the chance of enemies attacking that ally.",
        1,
        Target::ALLY,
        -1,
        0    // Toughness reduction: shields an ally, hits no one
    ) {}
    void useSkill(BattleContext& battleContext) override {

        // TODO: shield the ally (needs a StatusEffect)
        if (!battleContext.primaryAllyTarget) return;
        std::cout << "March 7th used The Power of Cuteness on " << battleContext.primaryAllyTarget->getName();

        auto& ally = battleContext.primaryAllyTarget;
        shieldBuff shield { (int)(ally->getDef() * 0.38), 3 };
        ally->addShield(shield);
    };
};

std::unique_ptr<Skill> createMarchSkill() {
    return std::make_unique<ThePowerOfCuteness>();
}