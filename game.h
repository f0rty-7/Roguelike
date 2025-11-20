#pragma once
#include "map.h"
#include "entity.h"
#include <vector>

struct Game {
    Map map;
    Actor player;
    std::vector<Actor> monsters;
    int treasures_total;
    int treasures_collected;
    bool running;
    bool won;

    Game();
    void init();
    void render();
    void handleInput(char c);
    void updateMonsters();
    void run(); 
};
