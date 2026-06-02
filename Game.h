#ifndef GAME_H
#define GAME_H

#include "DungeonBuilder.h"
#include "Monster.h"
#include <memory>

class Game {
private:
    std::vector<std::vector<std::unique_ptr<Room>>> dungeon;
    int playerX, playerY;
    int playerHealth;
    int playerStrength;
    int playerExperience;
    int gold;
    int dungeonWidth, dungeonHeight;
    
    void printMap() const;  // НОВЫЙ МЕТОД
    
public:
    Game();
    
    void loadDungeon(std::vector<std::vector<std::unique_ptr<Room>>>&& d);
    void start();
    void printStatus() const;
    bool move(char direction);
    
private:
    Room* getCurrentRoom();
    void fight(Monster* monster);
    void collectTreasure();
    bool checkVictory();
};

#endif