#include "../../entities/CharacterEnums.hpp"
#include <ncurses/curses.h>
#include <ncurses/ncurses.h>
#include <iostream>

enum class Element;

void initializeColors() {

    if(has_colors()) {
        std::cout << "initialized colors";
        start_color();

        init_pair(static_cast<short>(Element::Fire) + 1, COLOR_RED, COLOR_BLACK);
        init_pair(static_cast<short>(Element::Physical) + 1, COLOR_WHITE, COLOR_BLACK);
        init_pair(static_cast<short>(Element::Imaginary) + 1, COLOR_YELLOW, COLOR_BLACK);
        init_pair(static_cast<short>(Element::Ice) + 1, COLOR_BLUE, COLOR_BLACK);
        init_pair(static_cast<short>(Element::Lightning) + 1, COLOR_MAGENTA, COLOR_BLACK);
        init_pair(static_cast<short>(Element::Wind) + 1, COLOR_GREEN, COLOR_BLACK);
        init_pair(static_cast<short>(Element::Quantum) + 1, COLOR_CYAN, COLOR_BLACK);
    } else {
        std::cout << "no colors biatch";
    }
}