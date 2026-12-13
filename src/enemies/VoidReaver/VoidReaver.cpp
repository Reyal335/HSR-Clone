#include "VoidReaver.hpp"
#include <memory>

std::unique_ptr<EnemySkill> createVoidReaverSkill1();
std::unique_ptr<EnemySkill> createVoidReaverSkill2();

VoidReaver::VoidReaver(std::string id_)
    : Enemy(id_, 
        "Void Ranger", 
        Element::Physical, 
        163, 
        84, 
        62, 
        95, 
        0, 
        60,
        20) {
    // skill = createVoidReaverSkill();
    skills.push_back(std::move(createVoidReaverSkill1()));
    skills.push_back(std::move(createVoidReaverSkill2()));
}
