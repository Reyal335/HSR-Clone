#include "../../../entities/Basic.hpp"
#include <string>
#include <memory>
#include <iostream>
#include "../../../entities/Enemy.hpp"
#include "../../../gameplay/BattleContext.hpp"
#include "../../../entities/CharacterEnums.hpp"

enum class Target;

class CloudlancerArtNorthWind : public Basic {
public:
    CloudlancerArtNorthWind() : Basic(
        "Cloudlancer Art: North Wind",
        Element::Wind,
        Scope::Single,
        "Deals Wind DMG equal to 50%—110% of Dan Heng's ATK to a single enemy.",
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
            std::cout << "Dan Heng used Cloudlancer Art: North Wind, dealing wind damage to " << target->getName();
            target->reduceToughness(toughnessReduction, element);
        }
    }
};

std::unique_ptr<Basic> createDanHengBasic() {
    return std::make_unique<CloudlancerArtNorthWind>();
}
