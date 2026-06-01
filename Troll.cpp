#include "Troll.h"

Troll::Troll() 
    : Monster("Тролль", 70, 11, 150) {}  // было 100, 15

void Troll::roar() const {
    std::cout << "🗿 Тролль: " << name << " рычит: 'Ты маленький и вкусный!'\n";
}