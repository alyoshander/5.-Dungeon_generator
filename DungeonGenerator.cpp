#include "DungeonGenerator.h"
#include "MonsterFactory.h"
#include <queue>
#include <algorithm>
#include <iostream>

DungeonGenerator::DungeonGenerator(int w, int h, int rooms, int minPath) 
    : width(w), height(h), numberOfRooms(rooms), minPathLength(minPath) {
    std::random_device rd;
    gen = std::mt19937(rd());
}

bool DungeonGenerator::isPositionValid(int x, int y) const {
    return x >= 0 && x < width && y >= 0 && y < height;
}

std::vector<std::pair<int,int>> DungeonGenerator::getNeighbors(int x, int y) {
    std::vector<std::pair<int,int>> neighbors;
    
    if (x > 0) neighbors.push_back({x-1, y});
    if (x < width-1) neighbors.push_back({x+1, y});
    if (y > 0) neighbors.push_back({x, y-1});
    if (y < height-1) neighbors.push_back({x, y+1});
    
    std::shuffle(neighbors.begin(), neighbors.end(), gen);
    
    return neighbors;
}

int DungeonGenerator::calculateDistance(const RoomInfo& a, const RoomInfo& b) const {
    return std::abs(a.x - b.x) + std::abs(a.y - b.y);
}

void DungeonGenerator::ensureMinPathLength() {
    if (rooms.size() < 2) return;
    
    // Находим стартовую комнату (первую)
    RoomInfo& startRoom = rooms[0];
    
    // Пытаемся найти комнату на нужном расстоянии
    int bestIndex = -1;
    int bestDistance = 0;
    
    for (size_t i = 1; i < rooms.size(); ++i) {
        int dist = calculateDistance(startRoom, rooms[i]);
        if (dist > bestDistance) {
            bestDistance = dist;
            bestIndex = i;
        }
    }
    
    // Если самой дальней комнаты недостаточно, добавляем комнаты для удлинения пути
    while (bestDistance < minPathLength && rooms.size() < static_cast<size_t>(width * height)) {
        // Находим комнату, от которой можно продолжить
        int extensionIndex = bestIndex;
        
        // Пытаемся добавить комнату в том же направлении
        int dx = rooms[bestIndex].x - startRoom.x;
        int dy = rooms[bestIndex].y - startRoom.y;
        
        // Нормализуем направление
        if (dx != 0) dx = dx > 0 ? 1 : -1;
        if (dy != 0) dy = dy > 0 ? 1 : -1;
        
        int newX = rooms[bestIndex].x + dx;
        int newY = rooms[bestIndex].y + dy;
        
        // Проверяем, можно ли добавить новую комнату
        if (isPositionValid(newX, newY) && !roomMap[newY][newX]) {
            RoomInfo newRoom = {newX, newY, {}};
            rooms.push_back(newRoom);
            roomMap[newY][newX] = true;
            
            // Устанавливаем соединения
            rooms[bestIndex].connections.push_back({newX, newY});
            rooms.back().connections.push_back({rooms[bestIndex].x, rooms[bestIndex].y});
            
            bestIndex = rooms.size() - 1;
            bestDistance = calculateDistance(startRoom, rooms[bestIndex]);
        } else {
            // Пробуем другие направления
            bool added = false;
            auto neighbors = getNeighbors(rooms[bestIndex].x, rooms[bestIndex].y);
            for (auto [nx, ny] : neighbors) {
                if (!roomMap[ny][nx]) {
                    RoomInfo newRoom = {nx, ny, {}};
                    rooms.push_back(newRoom);
                    roomMap[ny][nx] = true;
                    
                    rooms[bestIndex].connections.push_back({nx, ny});
                    rooms.back().connections.push_back({rooms[bestIndex].x, rooms[bestIndex].y});
                    
                    bestIndex = rooms.size() - 1;
                    bestDistance = calculateDistance(startRoom, rooms[bestIndex]);
                    added = true;
                    break;
                }
            }
            if (!added) break;
        }
    }
}

void DungeonGenerator::growDungeon() {
    rooms.clear();
    roomMap.assign(height, std::vector<bool>(width, false));
    
    // Стартовая позиция (ближе к левому верхнему углу)
    int startX = 1 + (std::rand() % (width / 2));
    int startY = 1 + (std::rand() % (height / 2));
    
    rooms.push_back({startX, startY, {}});
    roomMap[startY][startX] = true;
    
    while (static_cast<int>(rooms.size()) < numberOfRooms) {
        bool added = false;
        
        std::vector<int> indices(rooms.size());
        for (size_t i = 0; i < rooms.size(); ++i) indices[i] = i;
        std::shuffle(indices.begin(), indices.end(), gen);
        
        for (int idx : indices) {
            auto neighbors = getNeighbors(rooms[idx].x, rooms[idx].y);
            
            for (auto [nx, ny] : neighbors) {
                if (!roomMap[ny][nx]) {
                    RoomInfo newRoom = {nx, ny, {}};
                    rooms.push_back(newRoom);
                    roomMap[ny][nx] = true;
                    
                    rooms[idx].connections.push_back({nx, ny});
                    rooms.back().connections.push_back({rooms[idx].x, rooms[idx].y});
                    
                    added = true;
                    break;
                }
            }
            
            if (added) break;
        }
        
        if (!added) break;
    }
}

DungeonBuilder DungeonGenerator::generate() {
    const int MAX_ATTEMPTS = 20;
    
    for (int attempt = 0; attempt < MAX_ATTEMPTS; ++attempt) {
        growDungeon();
        
        // Удлиняем путь при необходимости
        if (calculateDistance(rooms[0], rooms[rooms.size() - 1]) < minPathLength) {
            ensureMinPathLength();
        }
        
        // Проверяем длину пути
        int actualPathLength = calculateDistance(rooms[0], rooms[rooms.size() - 1]);
        
        if (actualPathLength >= minPathLength) {
            // Строим подземелье
            DungeonBuilder builder(width, height);
            
            // Добавляем комнаты
            for (const auto& roomInfo : rooms) {
                auto room = std::make_unique<Room>(roomInfo.x, roomInfo.y);
                
                std::string desc = "Комната";
                for (auto [cx, cy] : roomInfo.connections) {
                    if (cx > roomInfo.x) desc += " →";
                    else if (cx < roomInfo.x) desc += " ←";
                    else if (cy > roomInfo.y) desc += " ↓";
                    else if (cy < roomInfo.y) desc += " ↑";
                }
                room->setDescription(desc);
                
                builder.addRoom(roomInfo.x, roomInfo.y, std::move(room));
            }
            
            // Старт и выход
            std::pair<int,int> startPoint = {rooms[0].x, rooms[0].y};
            std::pair<int,int> exitPoint = {rooms[rooms.size() - 1].x, rooms[rooms.size() - 1].y};
            
            // Добавляем монстров и сокровища
            std::uniform_int_distribution<> monsterDist(0, 100);
            std::uniform_int_distribution<> treasureDist(0, 100);
            
            for (const auto& roomInfo : rooms) {
                if (roomInfo.x == startPoint.first && roomInfo.y == startPoint.second) {
                    continue;
                }
                
                if (roomInfo.x == exitPoint.first && roomInfo.y == exitPoint.second) {
                    builder.setExitInRoom(roomInfo.x, roomInfo.y);
                    continue;
                }
                
                if (monsterDist(gen) < 40) {
                    int monsterCount = std::uniform_int_distribution<>(1, 2)(gen);
                    for (int m = 0; m < monsterCount; ++m) {
                        auto monster = MonsterFactory::createRandomMonster();
                        builder.addMonsterToRoom(roomInfo.x, roomInfo.y, std::move(monster));
                    }
                }
                
                if (treasureDist(gen) < 25) {
                    builder.setTreasureInRoom(roomInfo.x, roomInfo.y);
                }
            }
            
            builder.setExitInRoom(exitPoint.first, exitPoint.second);
            builder.setStartRoom(startPoint.first, startPoint.second);
            
            return builder;
        }
        
        // Если путь слишком короткий, перегенерируем
        rooms.clear();
        roomMap.assign(height, std::vector<bool>(width, false));
    }
    
    // Fallback: создаём простой длинный коридор
    DungeonBuilder fallbackBuilder(width, height);
    for (int i = 0; i < minPathLength && i < width; ++i) {
        auto room = std::make_unique<Room>(i, 0);
        fallbackBuilder.addRoom(i, 0, std::move(room));
        if (i == minPathLength - 1) fallbackBuilder.setExitInRoom(i, 0);
    }
    fallbackBuilder.setStartRoom(0, 0);
    
    return fallbackBuilder;
}