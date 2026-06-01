#ifndef DRAGON_H
#define DRAGON_H

#include "Monster.h"

class Dragon : public Monster {
public:
    Dragon();
    void roar() const override;
    void attack() const override;
};

#endif