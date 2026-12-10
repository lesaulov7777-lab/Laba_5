#ifndef ANIMAL_H
#define ANIMAL_H

#include <memory>

class Animal {
protected:
    int x;
    int y;
    int direction;
    int age;
    int k;
    int eatenCount;
    int movesCount;
    bool alive;

    void turnIfNeeded();

public:
    Animal(int startX, int startY, int startDirection, int turnInterval);
    virtual ~Animal() = default;

    virtual void move(int width, int height) = 0;
    virtual bool isPredator() const = 0;
    virtual std::unique_ptr<Animal> reproduce() = 0;
    virtual int getMaxAge() const = 0;

    int getX() const;
    int getY() const;
    int getDirection() const;
    int getAge() const;
    void growOlder();
    void checkOldAge();
    bool isOnSameCell(const Animal& other) const;
    bool isAlive() const;
    void markDead();
    bool eat(Animal& prey);
    int getEatenCount() const;
};

#endif
