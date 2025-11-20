#pragma once
#include <vector>
#include <string>

struct Room {
    int x, y, w, h;
};

using Map = std::vector<std::string>;

struct Actor {
    int x, y;
    int hp;
    int hp_max;
    int atk;
    char glyph;
};
