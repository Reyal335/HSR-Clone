#pragma once
#include "Tui/Tui.hpp"

// A full screen of the game. Screens draw with tui::Screen / tui::Canvas and
// read keys with tui::readKey(); Menu starts and stops notcurses around them.
class Window {
protected:
    virtual ~Window() = default;
    virtual void displayWin() = 0;
};
