#include "DungeonBuilder.h"
#include <iostream>

DungeonBuilder::DungeonBuilder(int w, int h) : width(w), height(h) {
    // Не используем resize с аргументом!
    dungeon.resize(height);
    for (int i = 0; i < height; ++i) {
        dungeon[i].resize(width);
    }
}

void DungeonBuilder::addRoom(int x, int y, std::unique_ptr<Room> room) {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        dungeon[y][x] = std::move(room);  // ← std::move ОБЯЗАТЕЛЕН
    }
}

void DungeonBuilder::addMonsterToRoom(int x, int y, std::unique_ptr<Monster> monster) {
    if (x >= 0 && x < width && y >= 0 && y < height && dungeon[y][x]) {
        dungeon[y][x]->addMonster(std::move(monster));  // ← std::move
    }
}

void DungeonBuilder::setTreasureInRoom(int x, int y) {
    if (x >= 0 && x < width && y >= 0 && y < height && dungeon[y][x]) {
        dungeon[y][x]->setTreasure(true);
    }
}

void DungeonBuilder::setExitInRoom(int x, int y) {
    if (x >= 0 && x < width && y >= 0 && y < height && dungeon[y][x]) {
        dungeon[y][x]->setExit(true);
    }
}

void DungeonBuilder::connectRooms() {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (dungeon[y][x]) {
                std::string desc = "Комната";
                if (x > 0 && dungeon[y][x-1]) desc += " (проход на запад)";
                if (x < width-1 && dungeon[y][x+1]) desc += " (проход на восток)";
                if (y > 0 && dungeon[y-1][x]) desc += " (проход на север)";
                if (y < height-1 && dungeon[y+1][x]) desc += " (проход на юг)";
                dungeon[y][x]->setDescription(desc);
            }
        }
    }
}

std::vector<std::vector<std::unique_ptr<Room>>> DungeonBuilder::build() {
    connectRooms();
    return std::move(dungeon);  // ← std::move ОБЯЗАТЕЛЕН
}

void DungeonBuilder::printMap() const {
    std::cout << "\n=== КАРТА ПОДЗЕМЕЛЬЯ ===\n  ";
    for (int x = 0; x < width; ++x) std::cout << x;
    std::cout << "\n";
    
    for (int y = 0; y < height; ++y) {
        std::cout << y << " ";
        for (int x = 0; x < width; ++x) {
            if (dungeon[y][x]) {
                dungeon[y][x]->print();
            } else {
                std::cout << "#";
            }
        }
        std::cout << "\n";
    }
    std::cout << "Легенда: M-монстры, T-сокровище, E-выход, .-пустая комната, #-стена\n\n";
}

// Добавьте в public секцию класса DungeonBuilder:

void DungeonBuilder::setStartRoom(int x, int y) {
    if (x >= 0 && x < width && y >= 0 && y < height && dungeon[y][x]) {
        dungeon[y][x]->setDescription("🏠 Стартовая комната. Вы начали своё приключение здесь!");
    }
}

void DungeonBuilder::setStartAtZero() {
    if (!dungeon.empty() && !dungeon[0].empty() && dungeon[0][0]) {
        dungeon[0][0]->setDescription("Стартовая комната. Вы начали своё приключение здесь!");
    }
}