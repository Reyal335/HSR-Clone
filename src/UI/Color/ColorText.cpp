// #include "ColorText.hpp"
// #include <ncurses/curses.h>
// #include <string>
// #include "../../entities/Character.hpp"

// class Character;

// void ColorTextActionBar(WINDOW *window, int y, int x, Character& character)
// {
//     attron(COLOR_PAIR(1));
//     mvwprintw(window, y, x, "%s", character.getName().c_str());
//     attron(COLOR_PAIR(1));
// }