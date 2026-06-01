#ifndef TROLL_H
#define TROLL_H

#include "Monster.h"

class Troll : public Monster {
public:
    Troll();
    void roar() const override;
};

#endif