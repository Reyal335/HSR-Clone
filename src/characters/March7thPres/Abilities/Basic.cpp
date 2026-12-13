#include "../../../entities/Basic.hpp"
#include <string>
#include <memory>
#include <iostream>
#include "../../../entities/Enemy.hpp"
#include "../../../gameplay/BattleContext.hpp"
#include "../../../entities/CharacterEnums.hpp"


class Basic;
enum class Element : std::size_t;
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
        1,
        10   // Toughness reduction
    ) {}
    void useBasic(BattleContext& battleContext) override {
        int casterAtk = battleContext.caster->getAtk();
        double critChance = battleContext.caster->getCrit();
        double critDmg = battleContext.caster->getCritDmg();
        for (int index : battleContext.Targets) {
            auto& target = battleContext.allEnemies[index];
            if (!target) continue;
            target->takeDamage(critEngine(casterAtk, critChance, critDmg));
            std::cout << "March 7th used Frigid Cold Arrow, Dealing ice damage to " << target->getName();
            target->reduceToughness(toughnessReduction, element);
        }
    };
};

std::unique_ptr<Basic> createMarchBasic() {
    return std::make_unique<FrigidColdArrow>();
}