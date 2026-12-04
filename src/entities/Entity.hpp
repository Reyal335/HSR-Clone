#pragma once
#include <string>

class Entity {
protected: 
    std::string id;
    std::string name;

public:
    Entity(std::string id_, std::string name_) : id(id_), name(name_) {}
    std::string getId();
    std::string getName();

    bool operator==(const Entity& entity) const;
    virtual ~Entity() = default;
};