#include "../../../entities/Skill.hpp"
#include "../../../gameplay/BattleContext.hpp"
#include "../../../entities/CharacterEnums.hpp"

enum class Element : std::size_t;
class BattleContext;
enum class Scope;
enum class Target;


class RIPHomeRun : public Skill {
public:
    RIPHomeRun() : Skill(
        "RIP Home Run", 
        Element::Physical, 
        Scope::Blast, 
        "Deals Physical DMG equal to 50%—110% of the Trailblazer's ATK to a single enemy",
        1,
        Target::ENEMY,
        -1,
        20,  // Toughness reduction, main target
        10   // Toughness reduction, adjacent targets
    ) {}

    void useSkill(BattleContext& battleContext) override {
        for (auto& target : battleContext.Targets) {
            int atk = battleContext.caster->getAtk();
            double critChance = battleContext.caster->getCrit();
            double critDmg = battleContext.caster->getCritDmg();
            
            battleContext.allEnemies[target]->takeDamage(critEngine(atk * .50, critChance, critDmg)); // should change in the future depending on character level
            battleContext.allEnemies[target]->reduceToughness(toughnessReduction, element);
        }
    }
};

std::unique_ptr<RIPHomeRun> createStelleSkill() {
    return std::make_unique<RIPHomeRun>();
}