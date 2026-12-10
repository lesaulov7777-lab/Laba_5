#include "Prey.h"

Prey::Prey(int startX, int startY, int startDirection, int turnInterval)
    : Animal(startX, startY, startDirection, turnInterval) {
}

bool Prey::isPredator() const {
    return false;
}

int Prey::getMaxAge() const {
    return 10;
}

std::unique_ptr<Animal> Prey::reproduce() {
    if (!isAlive() || (age != 5 && age != 10)) {
        return nullptr;
    }

    return std::make_unique<Prey>(x, y, direction, k);
}

void Prey::move(int width, int height) {
    if (direction == 0) {
        y = (static_cast<long long>(y) - 1 + height) % height;
    } else if (direction == 1) {
        x = (static_cast<long long>(x) + 1) % width;
    } else if (direction == 2) {
        y = (static_cast<long long>(y) + 1) % height;
    } else if (direction == 3) {
        x = (static_cast<long long>(x) - 1 + width) % width;
    }

    turnIfNeeded();
}
