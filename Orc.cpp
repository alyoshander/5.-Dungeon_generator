#include "Orc.h"

Orc::Orc() 
    : Monster("Орк", 45, 9, 100) {}  // было 60, 12

void Orc::roar() const {
    std::cout << "👹 Орк: " << name << " ревёт: 'Кровь и честь!'\n";
}