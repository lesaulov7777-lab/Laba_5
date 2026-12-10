#include "Feeding.h"

void feedAnimals(std::vector<std::unique_ptr<Animal>>& animals) {
    for (const auto& predator : animals) {
        if (!predator->isAlive() || !predator->isPredator()) {
            continue;
        }

        for (const auto& animal : animals) {
            predator->eat(*animal);
        }
    }
}

void removeDeadAnimals(std::vector<std::unique_ptr<Animal>>& animals) {
    auto it = animals.begin();
    while (it != animals.end()) {
        if (!(*it)->isAlive()) {
            it = animals.erase(it);
        } else {
            ++it;
        }
    }
}
