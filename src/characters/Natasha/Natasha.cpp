#include "Natasha.hpp"
#include <string>

std::unique_ptr<Basic> createNatashaBasic();
std::unique_ptr<Skill> createNatashaSkill();

Natasha::Natasha(std::string id_)
    : Character(id_, "Natasha", Path::Abundance, Element::Physical,
                158, 64, 69, 98, 0, 45) {
    basic = createNatashaBasic();
    skill = createNatashaSkill();
    setGameStats();
}

void Natasha::characterTakeTurn() {

}
