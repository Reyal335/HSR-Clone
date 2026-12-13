#include "../../../entities/Skill.hpp"
#include <string>
#include <memory>
#include "../../../gameplay/BattleContext.hpp"
#include "../../../entities/CharacterEnums.hpp"

enum class Target;

class LoveHealAndChoose : public Skill {
public:
    LoveHealAndChoose() : Skill(
        "Love, Heal, and Choose",
        Element::Physical,
        Scope::Single,
        "Restores a single ally for 7%—11.2% of Natasha's Max HP plus 70—311.5. Restores the ally for another 4.8%—7.68% of Natasha's Max HP plus 48—213.6 at the beginning of each turn for 2 turn(s).",
        1,
        Target::ALLY,
        -1,
        0    // Toughness reduction: heals an ally, hits no one
    ) {}

    void useSkill(BattleContext& battleContext) override {
        // TODO: heal battleContext.primaryAllyTarget (Character needs a heal() and a max HP getter)
        auto& caster = battleContext.caster;
        battleContext.primaryAllyTarget->heal((caster->getMaxHealth() * 0.07) + 70);
        // TODO: apply the 2 turn heal over time (needs a StatusEffect)
    }
};

std::unique_ptr<Skill> createNatashaSkill() {
    return std::make_unique<LoveHealAndChoose>();
}
