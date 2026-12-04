#include "../../../entities/Skill.hpp"
#include "../../../gameplay/BattleContext.hpp"
#include "../../../entities/CharacterEnums.hpp"
#include "../../../entities/CharacterEnums.hpp"

enum class Element;
class BattleContext;
enum class Scope;


class RIPHomeRun : public Skill {
public:
    RIPHomeRun() : Skill(
        "RIP Home Run", 
        Element::Physical, 
        Scope::Blast, 
        "Deals Physical DMG equal to 50%—110% of the Trailblazer's ATK to a single enemy",
        1) {}

    void useSkill(BattleContext& battleContext) {

    }
};

std::unique_ptr<RIPHomeRun> createStelleSkill() {
    return std::make_unique<RIPHomeRun>();
}