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

class HuntingBlade : public EnemySkill {
public:
        HuntingBlade() : EnemySkill(
            "Hunting Blade", 
            Element::Imaginary, 
            Scope::Single, 
            "Deals minor Imaginary DMG (250% ATK) to a single target.",
            Target::ALLY,
            10   // Energy each hit character regenerates (placeholder)
        ) {}

        void use(BattleContext& battleContext) override {
            int casterAtk = battleContext.enemyCaster->getAtk();

            std::cout << "> Void Ranger uses Hunting Blade!" << std::endl;
            for (int index : battleContext.Targets) {
                auto& target = battleContext.allAllies[index];
                if (!target) continue;
                std::cout << "> Dealt " << casterAtk << " damage to " << target->getName() << "!";
                target->takeDamage(casterAtk);
            }
        }
};

std::unique_ptr<EnemySkill> createVoidReaverSkill2() {
    return std::make_unique<HuntingBlade>();
}
