#include "Room.h"
#include <iostream>

Room::Room(int xCoord, int yCoord) 
    : description("Обычная комната"), hasTreasure(false), isExit(false), x(xCoord), y(yCoord) {}

void Room::addMonster(std::unique_ptr<Monster> monster) {
    monsters.push_back(std::move(monster));  // ← std::move ОБЯЗАТЕЛЕН
}

void Room::enter() const {
    std::cout << "\n📌 " << description;
    if (x != 0 || y != 0) {
        std::cout << " (Координаты: " << x << "," << y << ")";
    }
    std::cout << "\n";
    
    if (hasTreasure) {
        std::cout << "💰 Здесь сундук с сокровищами! 💰\n";
    }
    
    if (isExit) {
        std::cout << "🚪 Здесь выход из подземелья! 🚪\n";
    }
    
    if (!monsters.empty()) {
        std::cout << "👾 В комнате монстры:\n";
        for (const auto& monster : monsters) {
            std::cout << "  - ";
            monster->printInfo();
        }
    } else {
        std::cout << "✨ Комната пуста.\n";
    }
}

void Room::print() const {
    char symbol = '.';
    if (hasTreasure) symbol = 'T';
    if (isExit) symbol = 'E';
    if (!monsters.empty()) symbol = 'M';
    
    std::cout << symbol;
}