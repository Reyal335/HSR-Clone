#include "../../../entities/Basic.hpp"
#include <string>
#include <iostream>
#include "../../../entities/Enemy.hpp"
#include "../../../entities/Character.hpp"
#include "../../../gameplay/BattleContext.hpp"
#include "../../../entities/CharacterEnums.hpp"

enum class Element;
enum class Scope;
enum class Target;

class VortexLeap : public Skill {
public:
        VortexLeap() : Skill(
            "Vortex Leap", 
            Element::Imaginary, 
            Scope::Blast, 
            "Deals minor Imaginary DMG (150% ATK) to a single target and units adjacent to the target.",
            0,
            Target::ALLY,  
            0
        ) {}

        void useSkill(BattleContext& battleContext) override {
            int casterAtk = battleContext.enemyCaster->getAtk();

            std::cout << "> Void Ranger uses Vortex Leap!" << std::endl;
            for (int index : battleContext.Targets) {
                auto& target = battleContext.allAllies[index];
                if (!target) continue;
                std::cout << "> Dealt " << casterAtk << " damage to " << target->getName() << "!";
                target->takeDamage(casterAtk);
            }
        }
};

std::unique_ptr<Skill> createVoidReaverSkill1() {
    return std::make_unique<VortexLeap>();
}
