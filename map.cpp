#include "entity.h"
#include "map.h"
#include <algorithm>
#include <ctime>
#include <iostream>

void initMap(Map& map) {
    map.assign(HEIGHT, std::string(WIDTH, '#'));
}

bool roomsOverlap(const Room& a, const Room& b) {
    return (a.x <= b.x + b.w && a.x + a.w >= b.x &&
        a.y <= b.y + b.h && a.y + a.h >= b.y);
}

void carveRoom(Map& map, const Room& r) {
    for (int y = r.y; y < r.y + r.h; y++) {
        for (int x = r.x; x < r.x + r.w; x++) {
            if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT)
                map[y][x] = '.';
        }
    }
}

void carveCorridor(Map& map, int x1, int y1, int x2, int y2) {
    for (int x = std::min(x1, x2); x <= std::max(x1, x2); x++)
        if (x >= 0 && x < WIDTH && y1 >= 0 && y1 < HEIGHT)
            map[y1][x] = '.';
    for (int y = std::min(y1, y2); y <= std::max(y1, y2); y++)
        if (x2 >= 0 && x2 < WIDTH && y >= 0 && y < HEIGHT)
            map[y][x2] = '.';
}

std::pair<int, int> center(const Room& r) {
    return { r.x + r.w / 2, r.y + r.h / 2 };
}

bool canPlacePlayer(const Map& map, int x, int y) {
    if (x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT) return false;
    return (map[y][x] == '.');
}

void placePlayer(Map& map, Actor& player, const Room& r) {
    auto [cx, cy] = center(r);
    if (canPlacePlayer(map, cx, cy)) {
        player.x = cx; player.y = cy;
        player.glyph = '@';
    }
}

void placeTreasures(Map& map, const Room& r, int count) {
    for (int i = 0; i < count; i++) {
        int tx = r.x + 1 + rand() % std::max(1, (r.w - 2));
        int ty = r.y + 1 + rand() % std::max(1, (r.h - 2));
        if (tx >= 0 && tx < WIDTH && ty >= 0 && ty < HEIGHT && map[ty][tx] == '.')
            map[ty][tx] = '$';
    }
}

void placePotion(Map& map, const Room& r, int count) {
    for (int i = 0; i < count; i++) {
        int tx = r.x + 1 + rand() % std::max(1, (r.w - 2));
        int ty = r.y + 1 + rand() % std::max(1, (r.h - 2));
        if (tx >= 0 && tx < WIDTH && ty >= 0 && ty < HEIGHT && map[ty][tx] == '.')
            map[ty][tx] = '!';
    }
}

void placeMonsters(Map& map, const Room& r, int count, std::vector<Actor>& monsters) {
    for (int i = 0; i < count; i++) {
        int mx = r.x + 1 + rand() % std::max(1, (r.w - 2));
        int my = r.y + 1 + rand() % std::max(1, (r.h - 2));
        if (mx >= 0 && mx < WIDTH && my >= 0 && my < HEIGHT && map[my][mx] == '.') {
            Actor m;
            m.x = mx; m.y = my; m.hp = 3 + rand() % 3; m.hp_max = m.hp; m.atk = 1; m.glyph = 'M';
            monsters.push_back(m);
            map[my][mx] = 'M';
        }
    }
}

void printMap(const Map& map) {
    for (int y = 0; y < HEIGHT; y++) {
        std::cout << map[y] << "\n";
    }
}

std::vector<Room> generateDungeon(Map& map) {
    srand((unsigned)time(nullptr));
    initMap(map);
    std::vector<Room> rooms;
    for (int i = 0; i < ROOM_COUNT; i++) {
        Room r;
        r.w = ROOM_MIN_SIZE + rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1);
        r.h = ROOM_MIN_SIZE + rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1);
        r.x = rand() % std::max(1, (WIDTH - r.w - 1));
        r.y = rand() % std::max(1, (HEIGHT - r.h - 1));

        bool overlap = false;
        for (auto& other : rooms) {
            if (roomsOverlap(r, other)) {
                overlap = true;
                break;
            }
        }
        if (!overlap) {
            carveRoom(map, r);
            if (!rooms.empty()) {
                auto [px, py] = center(rooms.back());
                auto [cx, cy] = center(r);
                carveCorridor(map, px, py, cx, cy);
            }
            rooms.push_back(r);
        }
    }
    return rooms;
}
