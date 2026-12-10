#include "Animal.h"

#include <stdexcept>

Animal::Animal(int startX, int startY, int startDirection, int turnInterval)
    : x(startX), y(startY), direction(startDirection), age(0), k(turnInterval),
      eatenCount(0), movesCount(0), alive(true) {
    if (startDirection < 0 || startDirection > 3 || turnInterval <= 0) {
        throw std::invalid_argument("направление должно быть от 0 до 3, а интервал поворота должен быть положительным");
    }
}

void Animal::turnIfNeeded() {
    movesCount++;
    if (movesCount % k == 0) {
        direction = (direction + 1) % 4;
    }
}

int Animal::getX() const { return x; }
int Animal::getY() const { return y; }
int Animal::getDirection() const { return direction; }
int Animal::getAge() const { return age; }

void Animal::growOlder() {
    if (isAlive()) {
        ++age;
    }
}

void Animal::checkOldAge() {
    if (isAlive() && age >= getMaxAge()) {
        markDead();
    }
}

bool Animal::isOnSameCell(const Animal& other) const {
    return x == other.x && y == other.y;
}
bool Animal::isAlive() const { return alive; }
void Animal::markDead() { alive = false; }

bool Animal::eat(Animal& prey) {
    if (!isAlive() || !isPredator() || !prey.isAlive() ||
        prey.isPredator() || !isOnSameCell(prey)) {
        return false;
    }

    prey.markDead();
    ++eatenCount;
    return true;
}

int Animal::getEatenCount() const { return eatenCount; }
