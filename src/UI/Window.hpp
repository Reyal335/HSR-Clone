#pragma once
#include <ncurses/curses.h>

class Window {
protected:
    WINDOW* create_window(int height, int width, int starty, int startx);
    void destroy_win(WINDOW *local_win);

    virtual ~Window() = default;
    virtual void displayWin() = 0;
};