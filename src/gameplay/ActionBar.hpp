#pragma once
#include <deque>
#include <memory>
#include "../entities/Entity.hpp"
#include "../entities/Character.hpp"
#include "../entities/Enemy.hpp"

class Character;
class CharacterLineup;
class Enemy;
class Entity;

class ActionBar {
private:
    std::deque<Entity*> queue;

public:
    void loadQueue(std::array<std::unique_ptr<Character>, 4>& characters, 
        std::array<std::unique_ptr<Enemy>, 5>& enemies);

    void printQueue();

    std::deque<Entity*>& getQueue();

    void moveEntities();

};
