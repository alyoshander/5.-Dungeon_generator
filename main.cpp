#include "DungeonGenerator.h"
#include "Game.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    
    std::cout << "=== ГЕНЕРАТОР ПОДЗЕМЕЛИЙ ===\n";
    std::cout << "Создаём случайное подземелье...\n\n";
    
    // Генерируем подземелье 7x7 с 15 комнатами
    DungeonGenerator generator(7, 7, 15, 10);
    DungeonBuilder builder = generator.generate();  // Нормально, если есть move constructor
    
    // Печатаем карту (не перемещает)
    builder.printMap();
    
    // Забираем подземелье (перемещаем)
    auto dungeon = builder.build();
    
    // Запускаем игру (перемещаем)
    Game game;
    game.loadDungeon(std::move(dungeon));
    game.start();
    
    return 0;
}