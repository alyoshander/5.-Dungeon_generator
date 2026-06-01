#include "Dragon.h"

Dragon::Dragon() 
    : Monster("Дракон", 200, 25, 500) {}

void Dragon::roar() const {
    std::cout << "🐉 Дракон: " << name << " рычит: 'Я сожгу твой мир!'\n";
}

void Dragon::attack() const {
    std::cout << name << " дышит огнём на всё поле боя!\n";
}