#ifndef PREY_H
#define PREY_H

#include "Animal.h"

class Prey : public Animal {
public:
    Prey(int startX, int startY, int startDirection, int turnInterval);
    void move(int width, int height) override;
    bool isPredator() const override;
    std::unique_ptr<Animal> reproduce() override;
    int getMaxAge() const override;
};

#endif
