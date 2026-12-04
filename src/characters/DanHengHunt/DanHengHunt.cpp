#include "DanHengHunt.hpp"
#include <string>

std::unique_ptr<Basic> createDanHengBasic();
std::unique_ptr<Skill> createDanHengSkill();

DanHengHunt::DanHengHunt(std::string id_)
    : Character(id_, "Dan Heng", Path::Hunt, Element::Wind,
                120, 74, 54, 110, 0, 50) {
    basic = createDanHengBasic();
    skill = createDanHengSkill();
    setGameStats();
}

void DanHengHunt::characterTakeTurn() {

}
