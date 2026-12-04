#include <iostream> 
#include <ncurses\curses.h>
#include <windows.h>
#include "characters/StelleDestruction/StelleDestruction.hpp"
#include "enemies/VoidReaver/VoidReaver.hpp"
#include "gameplay/Session.hpp"
#include <vector>
#include "entities/Character.hpp"
#include "UI/Menu/Menu.hpp"


using namespace std;

int cursesWindow() {

    Menu menu{};
    menu.displayWin();
    return 0;
}

int test() {

    return 0;
}


int main() {
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    #endif

    cursesWindow();

    return 0;
}
