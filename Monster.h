#ifndef MONSTER_H
#define MONSTER_H

#include <string>
#include <iostream>

class Monster {
protected:
    std::string name;
    int health;
    int strength;
    int experience;
    
public:
    Monster(const std::string& n, int hp, int str, int exp)
        : name(n), health(hp), strength(str), experience(exp) {}
    
    virtual ~Monster() = default;
    
    std::string getName() const { return name; }
    
    virtual void attack() const {
        std::cout << name << " атакует с силой " << strength << "!\n";
    }
    
    virtual void roar() const = 0;
    
    virtual void printInfo() const {
        std::cout << name << " [HP: " << health << ", STR: " << strength 
                  << ", EXP: " << experience << "]\n";
    }
    
    int getHealth() const { return health; }
    int getStrength() const { return strength; }
    int getExperience() const { return experience; }
    void takeDamage(int damage) { health -= damage; }
    bool isAlive() const { return health > 0; }
};

#endif