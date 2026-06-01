#include "DungeonGenerator.h"
#include "MonsterFactory.h"
#include <set>
#include <queue>

DungeonGenerator::DungeonGenerator(int w, int h, int rooms) 
    : width(w), height(h), numberOfRooms(rooms) {
    std::random_device rd;
    gen = std::mt19937(rd());
}

// BFS проверка, можно ли дойти от start до target
bool DungeonGenerator::isReachable(const std::vector<std::vector<bool>>& rooms, 
                                    std::pair<int,int> start, 
                                    std::pair<int,int> target) const {
    if (!rooms[start.second][start.first] || !rooms[target.second][target.first]) {
        return false;
    }
    
    std::queue<std::pair<int,int>> q;
    std::set<std::pair<int,int>> visited;
    
    q.push(start);
    visited.insert(start);
    
    int dx[] = {1, -1, 0, 0};
    int dy[] = {0, 0, 1, -1};
    
    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();
        
        if (x == target.first && y == target.second) {
            return true;
        }
        
        for (int i = 0; i < 4; ++i) {
            int nx = x + dx[i];
            int ny = y + dy[i];
            
            if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                if (rooms[ny][nx] && !visited.count({nx, ny})) {
                    visited.insert({nx, ny});
                    q.push({nx, ny});
                }
            }
        }
    }
    
    return false;
}

bool DungeonGenerator::hasAdjacentRoom(const std::vector<std::vector<bool>>& rooms, 
                                        std::pair<int,int> pos) const {
    int x = pos.first;
    int y = pos.second;
    
    // Проверяем четырёх соседей
    if (x > 0 && rooms[y][x-1]) return true;      // запад
    if (x < width-1 && rooms[y][x+1]) return true; // восток
    if (y > 0 && rooms[y-1][x]) return true;      // север
    if (y < height-1 && rooms[y+1][x]) return true; // юг
    
    return false;
}

DungeonBuilder DungeonGenerator::generate() {
    const int MAX_ATTEMPTS = 100;  // Защита от бесконечного цикла
    
    for (int attempt = 0; attempt < MAX_ATTEMPTS; ++attempt) {
        DungeonBuilder builder(width, height);
        
        std::uniform_int_distribution<> xDist(0, width - 1);
        std::uniform_int_distribution<> yDist(0, height - 1);
        std::uniform_int_distribution<> treasureDist(0, 100);
        
        std::set<std::pair<int, int>> usedPositions;
        std::vector<std::vector<bool>> rooms(height, std::vector<bool>(width, false));
        
        // Генерируем комнаты
        for (int i = 0; i < numberOfRooms; ++i) {
            int x, y;
            do {
                x = xDist(gen);
                y = yDist(gen);
            } while (usedPositions.count({x, y}) > 0);
            
            usedPositions.insert({x, y});
            rooms[y][x] = true;
            
            auto room = std::make_unique<Room>(x, y);
            builder.addRoom(x, y, std::move(room));
        }
        
        // Старт всегда в первой созданной комнате (0,0 если она существует)
        std::pair<int,int> startPoint = {0, 0};
        if (!rooms[0][0]) {
            // Если стартовая клетка не комната, ищем ближайшую комнату к (0,0)
            for (int y = 0; y < height; ++y) {
                for (int x = 0; x < width; ++x) {
                    if (rooms[y][x]) {
                        startPoint = {x, y};
                        break;
                    }
                }
                if (rooms[startPoint.second][startPoint.first]) break;
            }
        }
        
        // Выбираем случайную комнату для выхода
        std::vector<std::pair<int,int>> possibleExits;
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                if (rooms[y][x] && (x != startPoint.first || y != startPoint.second)) {
                    possibleExits.push_back({x, y});
                }
            }
        }
        
        if (possibleExits.empty()) continue;  // Нет комнат для выхода
        
        std::uniform_int_distribution<> exitDist(0, possibleExits.size() - 1);
        std::pair<int,int> exitPoint = possibleExits[exitDist(gen)];
        
        // ПРОВЕРКА: есть ли путь от старта до выхода?
        // Проверяем связность И наличие выхода из стартовой комнаты
        if (!isReachable(rooms, startPoint, exitPoint) || !hasAdjacentRoom(rooms, startPoint)) {
    continue;  // Перегенерируем
}
        
        // Успешно! Добавляем монстров, сокровища и выход
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                if (rooms[y][x]) {
                    // Добавляем монстров (но не в стартовой комнате и не на выходе)
                    if ((x != startPoint.first || y != startPoint.second) &&
                        (x != exitPoint.first || y != exitPoint.second)) {
                        
                        std::uniform_int_distribution<> monsterDist(0, 100);
                        if (monsterDist(gen) < 40) {
                            int monsterCount = std::uniform_int_distribution<>(1, 2)(gen);
                            for (int m = 0; m < monsterCount; ++m) {
                                auto monster = MonsterFactory::createRandomMonster();
                                builder.addMonsterToRoom(x, y, std::move(monster));
                            }
                        }
                    }
                    
                    // Сокровища в 30% комнат (но не в стартовой)
                    if ((x != startPoint.first || y != startPoint.second) && 
                        treasureDist(gen) < 30) {
                        builder.setTreasureInRoom(x, y);
                    }
                }
            }
        }
        
        // Устанавливаем выход
        builder.setExitInRoom(exitPoint.first, exitPoint.second);
        
        // Устанавливаем стартовую комнату (0,0) или ближайшую
        builder.setStartRoom(startPoint.first, startPoint.second);
        
        // Добавляем стартовое описание
        if (rooms[0][0]) {
            builder.setStartAtZero();
        }
        
        return builder;
    }
    
    // Если не получилось сгенерировать связное подземелье за MAX_ATTEMPTS попыток
    // Возвращаем простую связную структуру: 3 комнаты в ряд
    DungeonBuilder fallbackBuilder(width, height);
    for (int i = 0; i < 3 && i < width; ++i) {
        auto room = std::make_unique<Room>(i, 0);
        fallbackBuilder.addRoom(i, 0, std::move(room));
        if (i == 2) fallbackBuilder.setExitInRoom(i, 0);
    }
    
    return fallbackBuilder;
}