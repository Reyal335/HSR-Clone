#include "March7thPres.hpp"
#include <string>

std::unique_ptr<Basic> createMarchBasic();
std::unique_ptr<Skill> createMarchSkill();

March7thPres::March7thPres(std::string id_)
    : Character(id_, "March7th", Path::Preservation, Element::Ice,
                144, 69, 78, 101, 0.05, 60) {
    basic = createMarchBasic();
    skill = createMarchSkill();
}

void March7thPres::characterTakeTurn() {

}
