#ifndef DUNGEONGENERATOR_H
#define DUNGEONGENERATOR_H

#include "DungeonBuilder.h"
#include <random>
#include <memory>
#include <vector>

class DungeonGenerator {
private:
    int width;
    int height;
    int numberOfRooms;
    int minPathLength;  // НОВОЕ: минимальная длина пути
    std::mt19937 gen;
    
    struct RoomInfo {
        int x, y;
        std::vector<std::pair<int,int>> connections;
    };
    
    std::vector<RoomInfo> rooms;
    std::vector<std::vector<bool>> roomMap;
    
    bool isPositionValid(int x, int y) const;
    std::vector<std::pair<int,int>> getNeighbors(int x, int y);
    void growDungeon();
    int calculateDistance(const RoomInfo& a, const RoomInfo& b) const;
    void ensureMinPathLength();
    
public:
    DungeonGenerator(int w, int h, int rooms, int minPath = 10);
    
    DungeonBuilder generate();
};

#endif