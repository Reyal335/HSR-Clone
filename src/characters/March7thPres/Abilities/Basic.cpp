#include "../../../entities/Basic.hpp"
#include <string>
#include <memory>
#include <iostream>
#include "../../../entities/Enemy.hpp"
#include "../../../gameplay/BattleContext.hpp"
#include "../../../entities/CharacterEnums.hpp"


class Basic;
enum class Element;
class BattleContext;
enum class Scope;

class FrigidColdArrow : public Basic {
public:
    FrigidColdArrow() : Basic(
        "Frigid Cold Arrow", 
        Element::Ice, 
        Scope::Single,
        "Deals Ice DMG equal to 50%—110% of March 7th's ATK to a single enemy.",
        Target::ENEMY,
        1
    ) {}
    void useBasic(BattleContext& battleContext) override {
        int casterAtk = battleContext.caster->getAtk();
        for (int index : battleContext.Targets) {
            auto& target = battleContext.allEnemies[index];
            if (!target) continue;
            target->takeDamage(casterAtk);
            std::cout << "March 7th used Frigid Cold Arrow, Dealing ice damage to " << target->getName();
        }
    };
};

std::unique_ptr<Basic> createMarchBasic() {
    return std::make_unique<FrigidColdArrow>();
}