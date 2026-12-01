#include "Entity.hpp"
#include <string>

int Entity::getId() {
    return id;
}

bool Entity::operator==(const Entity& entity) const {
    return this->id == entity.id;
}

std::string Entity::getName() {
    return name;
}