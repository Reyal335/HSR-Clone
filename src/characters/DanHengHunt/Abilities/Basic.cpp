#include "../../../entities/Basic.hpp"
#include <string>
#include <memory>
#include <iostream>
#include "../../../entities/Enemy.hpp"
#include "../../../gameplay/BattleContext.hpp"
#include "../../../entities/CharacterEnums.hpp"

class CloudlancerArtNorthWind : public Basic {
public:
    CloudlancerArtNorthWind() : Basic(
        "Cloudlancer Art: North Wind",
        Element::Wind,
        Scope::Single,
        "Deals Wind DMG equal to 50%—110% of Dan Heng's ATK to a single enemy."
    ) {}

    void useBasic(BattleContext& battleContext) override {
        int casterAtk = battleContext.caster.getAtk();
        battleContext.currentTarget->takeDamage(casterAtk);
        std::cout << "Dan Heng used Cloudlancer Art: North Wind, dealing wind damage to " << battleContext.currentTarget->getName();
    }
};

std::unique_ptr<Basic> createDanHengBasic() {
    return std::make_unique<CloudlancerArtNorthWind>();
}
