#ifndef PREDATOR_H
#define PREDATOR_H

#include "Animal.h"

class Predator : public Animal {
public:
    Predator(int startX, int startY, int startDirection, int turnInterval);
    void move(int width, int height) override;
    bool isPredator() const override;
    std::unique_ptr<Animal> reproduce() override;
    int getMaxAge() const override;
};

#endif
