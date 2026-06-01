#ifndef MONSTERFACTORY_H
#define MONSTERFACTORY_H

#include "Monster.h"
#include <memory>
#include <random>

class MonsterFactory {
private:
    static std::random_device rd;
    static std::mt19937 gen;
    
public:
    enum class MonsterType {
        GOBLIN,
        ORC,
        TROLL,
        DRAGON,
        RANDOM
    };
    
    static std::unique_ptr<Monster> createMonster(MonsterType type);
    static std::unique_ptr<Monster> createRandomMonster();
    static std::unique_ptr<Monster> createBoss();
};

#endif