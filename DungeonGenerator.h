#ifndef DUNGEONGENERATOR_H
#define DUNGEONGENERATOR_H

#include "DungeonBuilder.h"
#include <random>
#include <memory>
#include <queue>
#include <set>

class DungeonGenerator {
private:
    int width;
    int height;
    int numberOfRooms;
    std::mt19937 gen;
    
    // Новые методы для проверки связности
    bool isReachable(const std::vector<std::vector<bool>>& rooms, 
                     std::pair<int,int> start, 
                     std::pair<int,int> target) const;
    // Добавьте в private секцию класса DungeonGenerator:
    bool hasAdjacentRoom(const std::vector<std::vector<bool>>& rooms, 
                     std::pair<int,int> pos) const;
public:
    DungeonGenerator(int w, int h, int rooms);
    
    DungeonBuilder generate();
};

#endif