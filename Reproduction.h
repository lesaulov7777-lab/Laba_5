#ifndef REPRODUCTION_H
#define REPRODUCTION_H

#include "Animal.h"

#include <memory>
#include <vector>

void reproduceAnimals(std::vector<std::unique_ptr<Animal>>& animals);

#endif
