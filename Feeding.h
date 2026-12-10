#ifndef FEEDING_H
#define FEEDING_H

#include "Animal.h"

#include <memory>
#include <vector>

void feedAnimals(std::vector<std::unique_ptr<Animal>>& animals);
void removeDeadAnimals(std::vector<std::unique_ptr<Animal>>& animals);

#endif
