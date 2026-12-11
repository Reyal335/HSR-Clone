#pragma once
#include <cstdint>
#include "../../entities/CharacterEnums.hpp"

// 24-bit colours for the whole TUI (0xRRGGBB). Notcurses takes RGB directly,
// so there are no colour pairs to register like there were in ncurses.
namespace theme {

// Surfaces, darkest to lightest
constexpr uint32_t BG     = 0x0E131C;   // screen background
constexpr uint32_t PANEL  = 0x151C28;   // panel body
constexpr uint32_t CARD   = 0x1B2433;   // chips, splash targets
constexpr uint32_t SELECT = 0x24314A;   // active row / main target
constexpr uint32_t LINE   = 0x2C374B;   // borders and empty bar track

// Text
constexpr uint32_t TEXT   = 0xD8DEE8;
constexpr uint32_t MUTED  = 0x8D98AC;
constexpr uint32_t FAINT  = 0x5A6579;

// Accents
constexpr uint32_t GOLD    = 0xE6BE68;   // titles, active turn, ready states
constexpr uint32_t ON_GOLD = 0x141A24;   // text drawn on a gold chip
constexpr uint32_t CYAN    = 0x63C7E8;   // targeting
constexpr uint32_t ORANGE  = 0xF5A623;   // target cursor brackets
constexpr uint32_t RED     = 0xE0605A;   // enemy HP
constexpr uint32_t GREEN   = 0x62C27D;
constexpr uint32_t YELLOW  = 0xE5C45A;
constexpr uint32_t WHITE   = 0xE9EDF3;   // toughness

// Ally HP goes green -> yellow (half or less) -> red (quarter or less).
constexpr uint32_t allyHp(int cur, int max) {
    if (cur * 4 <= max) return RED;
    if (cur * 2 <= max) return YELLOW;
    return GREEN;
}

constexpr uint32_t element(Element e) {
    switch (e) {
        case Element::Fire:      return 0xEE6A50;
        case Element::Physical:  return 0xD9DCE2;
        case Element::Imaginary: return 0xF0CC52;
        case Element::Ice:       return 0x6CB8F0;
        case Element::Lightning: return 0xB884F2;
        case Element::Wind:      return 0x62D49A;
        case Element::Quantum:   return 0x8F82F7;
    }
    return TEXT;
}

constexpr const char* elementTag(Element e) {
    switch (e) {
        case Element::Fire:      return "FIRE";
        case Element::Physical:  return "PHY";
        case Element::Imaginary: return "IMG";
        case Element::Ice:       return "ICE";
        case Element::Lightning: return "LGT";
        case Element::Wind:      return "WIND";
        case Element::Quantum:   return "QNT";
    }
    return "?";
}

} // namespace theme
