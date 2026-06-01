#ifndef DUNGEONBUILDER_H
#define DUNGEONBUILDER_H

#include "Room.h"
#include <vector>
#include <memory>

class DungeonBuilder {
private:
    std::vector<std::vector<std::unique_ptr<Room>>> dungeon;
    int width;
    int height;
    
public:
    DungeonBuilder(int w, int h);
    
    // Запрещаем копирование
    DungeonBuilder(const DungeonBuilder&) = delete;
    DungeonBuilder& operator=(const DungeonBuilder&) = delete;
    
    // Разрешаем перемещение
    DungeonBuilder(DungeonBuilder&& other) noexcept
        : dungeon(std::move(other.dungeon)), width(other.width), height(other.height) {}
    
    DungeonBuilder& operator=(DungeonBuilder&& other) noexcept {
        if (this != &other) {
            dungeon = std::move(other.dungeon);
            width = other.width;
            height = other.height;
        }
        return *this;
    }
    
    void addRoom(int x, int y, std::unique_ptr<Room> room);
    void addMonsterToRoom(int x, int y, std::unique_ptr<Monster> monster);
    void setTreasureInRoom(int x, int y);
    void setExitInRoom(int x, int y);
    void connectRooms();
    
    std::vector<std::vector<std::unique_ptr<Room>>> build();
    
    void printMap() const;
    void setStartAtZero();
    void setStartRoom(int x, int y);
};

#endif