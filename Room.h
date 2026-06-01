#ifndef ROOM_H
#define ROOM_H

#include "Monster.h"
#include <vector>
#include <memory>
#include <string>

class Room {
private:
    std::string description;
    std::vector<std::unique_ptr<Monster>> monsters;
    bool hasTreasure;
    bool isExit;
    int x, y;
    
public:
    Room(int xCoord, int yCoord);
    
    void addMonster(std::unique_ptr<Monster> monster);  // принимает unique_ptr
    
    void setTreasure(bool treasure) { hasTreasure = treasure; }
    void setExit(bool exit) { isExit = exit; }
    void setDescription(const std::string& desc) { description = desc; }
    
    bool hasMonsters() const { return !monsters.empty(); }
    bool hasTreasureRoom() const { return hasTreasure; }
    bool isExitRoom() const { return isExit; }
    
    void enter() const;
    void clearMonsters() { monsters.clear(); }
    
    int getX() const { return x; }
    int getY() const { return y; }
    
    void print() const;
};

#endif