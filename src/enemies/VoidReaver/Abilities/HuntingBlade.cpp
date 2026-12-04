#include "../../../entities/Basic.hpp"
#include <string>
#include <iostream>
#include "../../../entities/Enemy.hpp"
#include "../../../gameplay/BattleContext.hpp"
#include "../../../entities/CharacterEnums.hpp"

enum class Element;
enum class Scope;

class HuntingBlade : public Skill {
public:
        HuntingBlade() : Skill(
            "Vortex Leap", 
            Element::Imaginary, 
            Scope::Blast, 
            "Deals minor Imaginary DMG (250% ATK) to a single target.",
            0) {}

        void useSkill(BattleContext& battleContext) override {
            int casterAtk = battleContext.caster.getAtk(); 

            std::cout << "> Void Ranger uses Vortex Leap!" << std::endl;
            std::cout << "> Dealt " << casterAtk << " damage to " << battleContext.currentTarget->getName() << "!";
            battleContext.currentTarget->takeDamage(casterAtk);
        }
};

std::unique_ptr<Skill> createVoidReaverSkill2() {
    return std::make_unique<HuntingBlade>();
}
