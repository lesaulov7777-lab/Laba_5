#include "Predator.h"

Predator::Predator(int startX, int startY, int startDirection, int turnInterval)
    : Animal(startX, startY, startDirection, turnInterval) {
}

bool Predator::isPredator() const {
    return true;
}

int Predator::getMaxAge() const {
    return 20;
}

std::unique_ptr<Animal> Predator::reproduce() {
    if (!isAlive() || eatenCount < 2) {
        return nullptr;
    }

    auto child = std::make_unique<Predator>(x, y, direction, k);
    eatenCount -= 2;
    return child;
}

void Predator::move(int width, int height) {
    if (direction == 0) {
        y = ((static_cast<long long>(y) - 2) % height + height) % height;
    } else if (direction == 1) {
        x = (static_cast<long long>(x) + 2) % width;
    } else if (direction == 2) {
        y = (static_cast<long long>(y) + 2) % height;
    } else if (direction == 3) {
        x = ((static_cast<long long>(x) - 2) % width + width) % width;
    }

    turnIfNeeded();
}
