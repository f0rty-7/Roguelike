#include "game.h"
#include "utils.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>

Game::Game() {
    treasures_total = 0;
    treasures_collected = 0;
    running = true;
    won = false;
    player.hp = 10;
    player.atk = 3;
    player.glyph = '@';
    player.x = player.y = 1;
    player.hp_max = 10;
}

void Game::init() {
    monsters.clear();
    map.clear();
    map.resize(HEIGHT, std::string(WIDTH, '#'));
    auto rooms = generateDungeon(map);
    if (!rooms.empty()) {
        placePlayer(map, player, rooms[0]);
        if (rooms.size() > 1) {
            placeTreasures(map, rooms[1], 3);
        }
        for (size_t i = 2;i < rooms.size();++i) {
            placeTreasures(map, rooms[i], 1);
            if (rand() % 2 == 0) {
                placePotion(map, rooms[i], 1);
            }
        }
        if (rooms.size() > 2) {
            for (size_t i = 2; i < rooms.size(); ++i)
                placeMonsters(map, rooms[i], 2, monsters);
        }
    }
    treasures_total = 0;
    for (int y = 0;y < HEIGHT;++y) for (int x = 0;x < WIDTH;++x) if (map[y][x] == '$') ++treasures_total;
    treasures_collected = 0;
    running = true;
    won = false;
}

void Game::render() {
    Map drawing = map;
    for (auto& m : monsters) {
        if (m.hp > 0 && m.y >= 0 && m.y < HEIGHT && m.x >= 0 && m.x < WIDTH)
            drawing[m.y][m.x] = m.glyph;
    }
    if (player.hp > 0)
        drawing[player.y][player.x] = player.glyph;

    clearConsole();
    printMap(drawing);
    std::cout << "HP: " << player.hp << "/" << player.hp_max << "  ATK: " << player.atk
        << "  Treasures: " << treasures_collected << "/" << treasures_total
        << "  Monsters: " << std::count_if(monsters.begin(), monsters.end(), [](const Actor& a) { return a.hp > 0; })
        << "\n";
    std::cout << "Controls: w/a/s/d to move, q to quit. Move into M to attack, into $ to pick up, into ! to heal.\n";
    std::cout << "Goal: collect all treasures or kill all monsters.\n";
}

static Actor* monsterAt(std::vector<Actor>& monsters, int x, int y) {
    for (auto& m : monsters) if (m.hp > 0 && m.x == x && m.y == y) return &m;
    return nullptr;
}

void Game::handleInput(char c) {
    if (!running) return;
    int dx = 0, dy = 0;
    if (c == 'w') dy = -1;
    else if (c == 's') dy = 1;
    else if (c == 'a') dx = -1;
    else if (c == 'd') dx = 1;
    else if (c == 'q') { running = false; return; }
    else return;

    int nx = player.x + dx;
    int ny = player.y + dy;
    if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT) return;
    char dest = map[ny][nx];
    if (dest == '#') return; 
    if (dest == '.') {
        player.x = nx; player.y = ny;
    }
    else if (dest == '$') {
        player.x = nx; player.y = ny;
        ++treasures_collected;
        map[ny][nx] = '.';
    }
    else if (dest == '!') {
        player.x = nx; player.y = ny;
        player.hp += 4;
        if (player.hp > player.hp_max) player.hp = player.hp_max;
        map[ny][nx] = '.';
    }
    else if (dest == 'M') {
        Actor* m = monsterAt(monsters, nx, ny);
        if (m) {
            m->hp -= player.atk;
            if (m->hp <= 0) {
                map[ny][nx] = '.';
            }
            else {
            }
        }
        else {
            player.x = nx; player.y = ny;
        }
    }

    if (player.hp <= 0) {
        running = false;
        won = false;
        return;
    }

    bool monsters_alive = false;
    for (auto& m : monsters) if (m.hp > 0) { monsters_alive = true; break; }
    if (treasures_collected >= treasures_total || !monsters_alive) {
        running = false;
        won = true;
    }
}

void Game::updateMonsters() {
    for (auto& m : monsters) {
        if (m.hp <= 0) continue;
        int dx = player.x - m.x;
        int dy = player.y - m.y;
        if (std::abs(dx) + std::abs(dy) == 1) {
            player.hp -= m.atk;
            if (player.hp <= 0) { running = false; won = false; return; }
            continue;
        }
        int dir = rand() % 4;
        int nx = m.x + (dir == 0 ? -1 : dir == 1 ? 1 : 0);
        int ny = m.y + (dir == 2 ? -1 : dir == 3 ? 1 : 0);
        if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT) continue;
        if (map[ny][nx] == '.' && !(nx == player.x && ny == player.y)) {
            bool occupied = false;
            for (auto& o : monsters) if (&o != &m && o.hp > 0 && o.x == nx && o.y == ny) { occupied = true; break; }
            if (!occupied) {
                map[m.y][m.x] = '.';
                m.x = nx; m.y = ny;
                map[m.y][m.x] = 'M';
            }
        }
        else if (nx == player.x && ny == player.y) {
            player.hp -= m.atk;
            if (player.hp <= 0) { running = false; won = false; return; }
        }
    }
    if (player.hp <= 0) { running = false; won = false; }
}

void Game::run() {
    while (running) {
        render();
        char c = getInputChar();
        handleInput(c);
        updateMonsters();
    }
    render();
    if (won) std::cout << "\nYou won!\n";
    else std::cout << "\nGame Over. You lost or quit.\n";
}
