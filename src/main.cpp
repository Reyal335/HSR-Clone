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


    std::unique_ptr<StelleDestruction> stelle = std::make_unique<StelleDestruction>(1);
    // std::cout << "StelleDestruction encounters a voidranger! " << std::endl;

    // std::cout << stelle->getName();
    // stelle->getHealth();
    // std::cout << voidRanger->getName();
    // voidRanger->getHealth();

    // stelle->performBasic(*voidRanger);
    // voidRanger->getHealth();
    std::vector<std::unique_ptr<Character>> roster;
    roster.push_back(std::move(stelle));

    Session session{std::move(roster)};
    session.startSession(1, 2);

    return 0;
}


int main() {
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    #endif

    char input;

    std::cout << "Select Mode: " << std::endl;
    std::cout << "[T] CLI test" << std::endl;
    std::cout << "[N] NCurses" << std::endl;
    std::cin >> input;

    if (input == 't') {
        test();
    } else {
        cursesWindow();
    }

    return 0;
}
