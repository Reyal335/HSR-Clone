#include "Entity.hpp"
#include <string>

const std::string& Entity::getId() const {
    return id;
}

bool Entity::operator==(const Entity& entity) const {
    return this->id == entity.id;
}

const std::string& Entity::getName() const {
    return name;
}
