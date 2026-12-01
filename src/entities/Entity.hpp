#pragma once
#include <string>

class Entity {
protected: 
    int id;
    std::string name;

public:
    Entity(int id_, std::string name_) : id(id_), name(name_) {}
    int getId();
    std::string getName();

    bool operator==(const Entity& entity) const;
    virtual ~Entity() = default;
};