#include "../../../entities/Basic.hpp"
#include <string>
#include <iostream>
#include "../../../entities/Enemy.hpp"
#include "../../../gameplay/BattleContext.hpp"
#include "../../../entities/CharacterEnums.hpp"

class BattleContext;
enum class Scope;
enum class Element : std::size_t;
enum class Target;

class StelleFarewellHit : public Basic {
public:
        StelleFarewellHit() : Basic(
            "Farewell Hit", 
            Element::Physical, 
            Scope::Single,
            "Deals Physical DMG equal to 62.5%—137.5% of the Trailblazer's ATK to a single enemy and enemies adjacent to it.",
            Target::ENEMY,
            1,
            10   // Toughness reduction
        ) {
        }

        void useBasic(BattleContext& battleContext) override {
            auto& caster = battleContext.caster;
            int casterAtk = caster->getAtk();
            double critChance = caster->getCrit();
            double critDmg = caster->getCritDmg();

            std::cout << "> Stelle uses Farewell Hit! Hit her bat against " << std::endl;
            for (int index : battleContext.Targets) {
                auto& target = battleContext.allEnemies[index];
                if (!target) continue;
                std::cout << "> Dealt " << casterAtk << " damage to " << target->getName() << "!";

                // Damage 
                target->takeDamage(critEngine(casterAtk * .62, critChance, critDmg));
                // Break
                target->reduceToughness(toughnessReduction, element);
            }
        }
};

std::unique_ptr<Basic> createStelleBasic() {
    return std::make_unique<StelleFarewellHit>();
}
