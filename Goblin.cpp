#include "Goblin.h"

Goblin::Goblin() 
    : Monster("Гоблин", 25, 6, 50) {}  // было 30, 8

void Goblin::roar() const {
    std::cout << "🥷 Гоблин: " << name << " визжит: 'Заберу твои монетки!'\n";
}