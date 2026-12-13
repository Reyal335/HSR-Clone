#include "../../../entities/EnemySkill.hpp"
#include <string>
#include <iostream>
#include "../../../entities/Enemy.hpp"
#include "../../../entities/Character.hpp"
#include "../../../gameplay/BattleContext.hpp"
#include "../../../entities/CharacterEnums.hpp"

enum class Element : std::size_t;
enum class Scope;
enum class Target;

class VortexLeap : public EnemySkill {
public:
        VortexLeap() : EnemySkill(
            "Vortex Leap", 
            Element::Imaginary, 
            Scope::Blast, 
            "Deals minor Imaginary DMG (150% ATK) to a single target and units adjacent to the target.",
            Target::ALLY,
            10   // Energy each hit character regenerates (placeholder)
        ) {}

        void use(BattleContext& battleContext) override {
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

std::unique_ptr<EnemySkill> createVoidReaverSkill1() {
    return std::make_unique<VortexLeap>();
}
