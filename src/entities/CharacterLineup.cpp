#include "CharacterLineup.hpp"
#include "Character.hpp"
#include <array>
#include <memory>

void CharacterLineup::placeAlly(std::unique_ptr<Character> newCharacter) {
    if (count == 4) return;
    for (int i = 0; i < slots.size(); i++) {
        if (slots[i] == nullptr) {
            slots[i] = std::move(newCharacter);
            count++;
            return;
        }
    } 
}

bool CharacterLineup::isOccupied(int index) {
    if (!(index >= 0 && index < NUM_SLOTS)) return true;
    
    if (slots[index] != nullptr) {
        return true;
    } else return false;
}

size_t CharacterLineup::getCount() {
    return count;
}

std::array<std::unique_ptr<Character>, 4>& CharacterLineup::getLineup() {
    return slots;
}