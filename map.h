#pragma once
#include "entity.h"
#include <vector>
#include <cstdlib>

const int WIDTH = 60;
const int HEIGHT = 25;

const int ROOM_COUNT = 8;
const int ROOM_MIN_SIZE = 4;
const int ROOM_MAX_SIZE = 8;

void initMap(Map& map);
bool roomsOverlap(const Room& a, const Room& b);
void carveRoom(Map& map, const Room& r);
void carveCorridor(Map& map, int x1, int y1, int x2, int y2);
std::pair<int, int> center(const Room& r);
bool canPlacePlayer(const Map& map, int x, int y);
void placePlayer(Map& map, Actor& player, const Room& r);
void placeTreasures(Map& map, const Room& r, int count);
void placeMonsters(Map& map, const Room& r, int count, std::vector<Actor>& monsters);
void placePotion(Map& map, const Room& r, int count);
void printMap(const Map& map);
std::vector<Room> generateDungeon(Map& map);
