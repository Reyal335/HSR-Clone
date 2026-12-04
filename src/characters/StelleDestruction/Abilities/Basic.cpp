#include "../../../entities/Basic.hpp"
#include <string>
#include <iostream>
#include "../../../entities/Enemy.hpp"
#include "../../../gameplay/BattleContext.hpp"
#include "../../../entities/CharacterEnums.hpp"

class BattleContext;
enum class Scope;
enum class Element;

class StelleFarewellHit : public Basic {

public:
        StelleFarewellHit() : Basic(
            "Farewell Hit", 
            Element::Physical, 
            Scope::Single,
            "Deals Physical DMG equal to 62.5%—137.5% of the Trailblazer's ATK to a single enemy and enemies adjacent to it."
        ) {}

        void useBasic(BattleContext& battleContext) override {
            int casterAtk = battleContext.caster.getAtk();

            std::cout << "> Stelle uses Farewell Hit! Hit her bat against " << std::endl;
            std::cout << "> Dealt " << casterAtk << " damage to " << battleContext.currentTarget->getName() << "!";
            battleContext.currentTarget->takeDamage(casterAtk);
        }
};

std::unique_ptr<Basic> createStelleBasic() {
    return std::make_unique<StelleFarewellHit>();
}
