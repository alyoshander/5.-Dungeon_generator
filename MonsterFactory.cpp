#include "MonsterFactory.h"
#include "Goblin.h"
#include "Orc.h"
#include "Troll.h"
#include "Dragon.h"

std::random_device MonsterFactory::rd;
std::mt19937 MonsterFactory::gen(rd());

std::unique_ptr<Monster> MonsterFactory::createMonster(MonsterType type) {
    switch(type) {
        case MonsterType::GOBLIN:
            return std::make_unique<Goblin>();
        case MonsterType::ORC:
            return std::make_unique<Orc>();
        case MonsterType::TROLL:
            return std::make_unique<Troll>();
        case MonsterType::DRAGON:
            return std::make_unique<Dragon>();
        default:
            return createRandomMonster();
    }
}

std::unique_ptr<Monster> MonsterFactory::createRandomMonster() {
    std::uniform_int_distribution<> dist(0, 2); // 0-2: гоблин, орк, тролль
    
    switch(dist(gen)) {
        case 0: return std::make_unique<Goblin>();
        case 1: return std::make_unique<Orc>();
        case 2: return std::make_unique<Troll>();
        default: return std::make_unique<Goblin>();
    }
}

std::unique_ptr<Monster> MonsterFactory::createBoss() {
    return std::make_unique<Dragon>();
}