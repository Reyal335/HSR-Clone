#pragma once
#include <cstddef>
#include <array>
#include <memory>

class Character;

class CharacterLineup {
protected:
    static constexpr size_t NUM_SLOTS = 4;
    std::array<std::unique_ptr<Character>, 4> slots;
    size_t count = 0;

    // indices adjacent to defaultIncex (middle)
    size_t openSlot = 0;


public: 
    void placeAlly (std::unique_ptr<Character> newCharacter);
    bool isOccupied(int index);
    void displayLineup();
    size_t getCount();

    std::array<std::unique_ptr<Character>, 4>& getLineup();
};