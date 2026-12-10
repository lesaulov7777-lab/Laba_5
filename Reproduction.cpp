#include "Reproduction.h"

#include <utility>

void reproduceAnimals(std::vector<std::unique_ptr<Animal>>& animals) {
    std::vector<std::unique_ptr<Animal>> newborns;

    for (const auto& animal : animals) {
        auto child = animal->reproduce();
        if (child != nullptr) {
            newborns.push_back(std::move(child));
        }
    }

    for (auto& child : newborns) {
        animals.push_back(std::move(child));
    }
}
