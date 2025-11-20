#include "game.h"
#include <iostream>

int main() {
    Game game;
    game.init();
    std::cout << "Welcome to the console roguelike! Press any key to start...\n";
    char c; std::cin.get();
    game.run();
    return 0;
}
