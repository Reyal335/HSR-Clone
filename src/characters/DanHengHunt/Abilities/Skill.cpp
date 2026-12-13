#include "../../../entities/Skill.hpp"
#include <string>
#include <memory>
#include "../../../entities/Enemy.hpp"
#include "../../../gameplay/BattleContext.hpp"
#include "../../../entities/CharacterEnums.hpp"

enum class Target;

class CloudlancerArtTorrent : public Skill {
public:
    CloudlancerArtTorrent() : Skill(
        "Cloudlancer Art: Torrent",
        Element::Wind,
        Scope::Single,
        "Deals Wind DMG equal to 130%—286% of Dan Heng's ATK to a single enemy. When DMG dealt by Skill triggers CRIT Hit, there is a 100% base chance to reduce the target's SPD by 12% for 2 turn(s).",
        1,
        Target::ENEMY,
        -1,
        20   // Toughness reduction
    ) {}

    void useSkill(BattleContext& battleContext) override {
        const int casterAtk = battleContext.caster->getAtk();
        const double critChance = battleContext.caster->getCrit();
        const double critDmg = battleContext.caster->getCritDmg();
        for (int index : battleContext.Targets) {
            auto& target = battleContext.allEnemies[index];
            if (!target) continue;
            target->takeDamage(critEngine(casterAtk * 1.3, critChance, critDmg));
            target->reduceToughness(toughnessReduction, element);
        }
        // TODO: on CRIT, apply the SPD reduction (needs a StatusEffect)
    }
};

std::unique_ptr<Skill> createDanHengSkill() {
    return std::make_unique<CloudlancerArtTorrent>();
}
