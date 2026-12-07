#pragma once
#include <string>
#include <utility>

class Entity {
protected: 
    std::string id;
    std::string name;

public:
    Entity(std::string id_, std::string name_) : id(std::move(id_)), name(std::move(name_)) {}
    const std::string& getId() const;
    const std::string& getName() const;

    bool operator==(const Entity& entity) const;
    virtual ~Entity() = default;
};
