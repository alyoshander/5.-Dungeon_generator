#include "Game.h"
#include "MonsterFactory.h"
#include <iostream>
#include <limits>

Game::Game() 
    : playerX(0), playerY(0), playerHealth(150),  // было 100
      playerStrength(15), playerExperience(0), gold(0) {}

void Game::loadDungeon(std::vector<std::vector<std::unique_ptr<Room>>>&& d) {
    dungeon = std::move(d);
}

Room* Game::getCurrentRoom() {
    if (playerY >= 0 && playerY < static_cast<int>(dungeon.size()) &&
        playerX >= 0 && playerX < static_cast<int>(dungeon[0].size())) {
        return dungeon[playerY][playerX].get();
    }
    return nullptr;
}

void Game::fight(Monster* monster) {
    std::cout << "\n⚔️ НАЧАЛО БОЯ! ⚔️\n";
    monster->roar();
    
    while (playerHealth > 0 && monster->isAlive()) {
        // Игрок атакует
        int damage = playerStrength + (std::rand() % 10);
        monster->takeDamage(damage);
        std::cout << "🗡️ Вы нанесли " << damage << " урона! У монстра осталось " 
                  << monster->getHealth() << " HP\n";
        
        if (!monster->isAlive()) break;
        
        // Монстр атакует (уменьшим урон)
damage = (monster->getStrength() / 2) + (std::rand() % 8);  // было без деления
        playerHealth -= damage;
        std::cout << "👊 " << monster->getName() << " нанёс " << damage 
                  << " урона! У вас осталось " << playerHealth << " HP\n";
    }
    
        if (!monster->isAlive()) {
            std::cout << "\n🏆 ПОБЕДА! +" << monster->getExperience() << " опыта!\n";
            playerExperience += monster->getExperience();
    
        // ДОБАВИТЬ ЛЕЧЕНИЕ ПОСЛЕ БОЯ
        int healAfterFight = 10 + (std::rand() % 20);
        playerHealth += healAfterFight;
        if (playerHealth > 150) playerHealth = 150;  // Максимум 150
        std::cout << "💚 После боя вы восстановили " << healAfterFight << " HP!\n";
            
        // Шанс получить золото
        if (std::rand() % 100 < 50) {
            int foundGold = 20 + (std::rand() % 50);
            gold += foundGold;
            std::cout << "💰 Вы нашли " << foundGold << " золота!\n";
        }
        
        // Шанс выпадения зелья (восстановление здоровья)
        if (std::rand() % 100 < 30) {
            int heal = 20 + (std::rand() % 30);
            playerHealth += heal;
            if (playerHealth > 100) playerHealth = 100;
            std::cout << "🧪 Вы нашли зелье! +" << heal << " HP\n";
        }
    }
}

void Game::collectTreasure() {
    int treasure = 50 + (std::rand() % 100);
    gold += treasure;
    std::cout << "💰 Вы нашли сундук с " << treasure << " золотом! Теперь у вас " 
              << gold << " золота.\n";
}

bool Game::checkVictory() {
    Room* current = getCurrentRoom();
    if (current && current->isExitRoom()) {
        std::cout << "\n🎉 ПОЗДРАВЛЯЮ! 🎉\n";
        std::cout << "Вы нашли выход из подземелья!\n";
        std::cout << "Финальный счёт:\n";
        std::cout << "  - Опыт: " << playerExperience << "\n";
        std::cout << "  - Золото: " << gold << "\n";
        std::cout << "  - Здоровье: " << playerHealth << "/100\n";
        
        if (playerHealth > 0 && playerExperience > 100) {
            std::cout << "\n⭐ Вы герой! ⭐\n";
        }
        return true;
    }
    return false;
}

void Game::printStatus() const {
    std::cout << "\n❤️ " << playerHealth << "/100 HP | ⚔️ " << playerStrength 
              << " STR | ✨ " << playerExperience << " EXP | 💰 " << gold << " GOLD\n";
}

bool Game::move(char direction) {
    int newX = playerX;
    int newY = playerY;
    
    switch(direction) {
        case 'w': case 'W': newY--; break;
        case 's': case 'S': newY++; break;
        case 'a': case 'A': newX--; break;
        case 'd': case 'D': newX++; break;
        default: return false;
    }
    
    if (newY >= 0 && newY < static_cast<int>(dungeon.size()) &&
        newX >= 0 && newX < static_cast<int>(dungeon[0].size()) &&
        dungeon[newY][newX] != nullptr) {
        
        playerX = newX;
        playerY = newY;
        
        Room* room = getCurrentRoom();
        room->enter();
        
        // Бой с монстрами
        if (room->hasMonsters()) {
            // Берём монстров из комнаты
            // Упрощённо: сражаемся с первым монстром
            std::cout << "Вам придётся сражаться!\n";
            
            // Создаём временного монстра для боя (в реальном коде нужно брать из комнаты)
            auto monster = MonsterFactory::createRandomMonster();
            fight(monster.get());
            
            room->clearMonsters();  // Очищаем после боя
        }
        
        // Сбор сокровищ
        if (room->hasTreasureRoom()) {
            collectTreasure();
            room->setTreasure(false);
        }
        
        return true;
    }
    
    std::cout << "❌ Там стена!\n";
    return false;
}

void Game::start() {
    std::cout << "\n=== ДОБРО ПОЖАЛОВАТЬ В ПОДЗЕМЕЛЬЕ ===\n";
    std::cout << "Управление: W(вверх), S(вниз), A(влево), D(вправо), Q(выход)\n";
    std::cout << "Цель: найти выход (E) и выжить!\n";
    std::cout << "💡 СОВЕТ: После каждого боя вы восстанавливаете HP!\n";
    std::cout << "💡 СОВЕТ: Ищите сундуки (T) с сокровищами!\n\n";
     
    char input;
    bool gameRunning = true;
    
    while (gameRunning && playerHealth > 0) {
        printStatus();
        
        Room* current = getCurrentRoom();
        if (current) current->enter();
        
        std::cout << "\nВаш ход: ";
        std::cin >> input;
        
        switch(input) {
            case 'w': case 'W':
            case 's': case 'S':
            case 'a': case 'A':
            case 'd': case 'D':
                move(input);
                if (checkVictory()) gameRunning = false;
                break;
            case 'q': case 'Q':
                std::cout << "Выход из игры...\n";
                gameRunning = false;
                break;
            default:
                std::cout << "Неверная команда!\n";
        }
    }
    
    if (playerHealth <= 0) {
        std::cout << "\n💀 ВЫ УМЕРЛИ... 💀\n";
        std::cout << "Вы набрали " << playerExperience << " опыта и нашли " 
                  << gold << " золота.\n";
    }
}