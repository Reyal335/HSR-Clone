#include "../../../entities/Basic.hpp"
#include <string>
#include <memory>
#include <iostream>
#include "../../../entities/Enemy.hpp"
#include "../../../gameplay/BattleContext.hpp"
#include "../../../entities/CharacterEnums.hpp"

enum class Target;

class BehindTheKindness : public Basic {
public:
    BehindTheKindness() : Basic(
        "Behind the Kindness",
        Element::Physical,
        Scope::Single,
        "Deals Physical DMG equal to 50%—110% of Natasha's ATK to a single enemy.",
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
            std::cout << "Natasha used Behind the Kindness, dealing physical damage to " << target->getName();
            target->reduceToughness(toughnessReduction, element);
        }

    }
};

std::unique_ptr<Basic> createNatashaBasic() {
    return std::make_unique<BehindTheKindness>();
}
