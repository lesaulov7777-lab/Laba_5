#include "Animal.h"
#include "Feeding.h"
#include "Predator.h"
#include "Prey.h"
#include "Reproduction.h"

#include <charconv>
#include <cstddef>
#include <iostream>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unistd.h>
#include <vector>

namespace {

int readNumber(bool interactive, const std::string& field, int minimum,
               int maximum = std::numeric_limits<int>::max()) {
    const std::string range = std::to_string(minimum) + "–" + std::to_string(maximum);
    while (true) {
        std::string token;
        std::string error;

        if (interactive) {
            std::cout << "Введите " << field << " (" << range << "): " << std::flush;
            std::string line;
            if (!std::getline(std::cin, line)) {
                throw std::runtime_error(std::cin.bad() ? "Не удалось прочитать ввод"
                                                       : "Ввод завершён. Симуляция отменена");
            }
            std::istringstream input(line);
            std::string extra;
            if (!(input >> token) || (input >> extra)) {
                error = "введите одно целое число";
            }
        } else if (!(std::cin >> token)) {
            throw std::runtime_error(field + ": " +
                (std::cin.bad() ? "не удалось прочитать данные" : "не хватает данных"));
        }

        if (error.empty()) {
            std::string_view digits(token);
            if (!digits.empty() && digits.front() == '+') {
                digits.remove_prefix(1);
                if (digits.empty() || digits.front() < '0' || digits.front() > '9') {
                    error = "ожидалось целое число";
                }
            }
            int value{};
            const auto parsed = std::from_chars(digits.data(), digits.data() + digits.size(), value);
            if (!error.empty() || parsed.ptr != digits.data() + digits.size() ||
                parsed.ec == std::errc::invalid_argument) {
                error = "ожидалось целое число";
            } else if (parsed.ec == std::errc::result_out_of_range ||
                       value < minimum || value > maximum) {
                error = "допустимый диапазон " + range;
            } else {
                return value;
            }
        }

        if (!interactive) {
            throw std::runtime_error(field + ": " + error);
        }
        std::cerr << "Ошибка (" << field << "): " << error << ". Попробуйте ещё раз.\n";
    }
}

void runSimulation(bool interactive) {
    if (interactive) {
        std::cout << "ЛР5 — Хищник и жертва\n"
                     "Координаты отсчитываются от нуля. Точка (0, 0) — верхний левый угол.\n"
                     "Направления: 0 — вверх, 1 — вправо, 2 — вниз, 3 — влево.\n"
                     "Можно задать 0 ходов, чтобы увидеть начальное поле.\n\n";
    }

    const int width = readNumber(interactive, "ширину поля", 1);
    const int height = readNumber(interactive, "высоту поля", 1);
    const int turns = readNumber(interactive, "число ходов", 0);
    const int preyCount = readNumber(interactive, "число жертв", 0);
    const int predatorCount = readNumber(interactive, "число хищников", 0);

    std::vector<std::unique_ptr<Animal>> animals;
    // Аргументы: x, y, direction, k.
    // x и y — начальная клетка; direction: 0 — вверх, 1 — вправо,
    // 2 — вниз, 3 — влево; k — через сколько движений зверь поворачивает.
    // Возраст и число съеденных жертв равны 0, животное сначала живо.
    for (int group = 0; group < 2; ++group) {
        int count = group == 0 ? preyCount : predatorCount;
        for (int i = 0; i < count; ++i) {
            const std::string label = std::string(group == 0 ? "жертва " : "хищник ") +
                                      std::to_string(i + 1);
            if (interactive) {
                std::cout << "\n" << (group == 0 ? "Жертва " : "Хищник ") << i + 1
                          << " из " << count << "\n";
            }
            const int x = readNumber(interactive, "координату x (" + label + ")", 0, width - 1);
            const int y = readNumber(interactive, "координату y (" + label + ")", 0, height - 1);
            const int direction = readNumber(interactive, "направление (" + label + ")", 0, 3);
            const int k = readNumber(interactive, "интервал поворота в ходах (" + label + ")", 1);
            if (group == 0) {
                animals.push_back(std::make_unique<Prey>(x, y, direction, k));
            } else {
                animals.push_back(std::make_unique<Predator>(x, y, direction, k));
            }
        }
    }

    if (!interactive) {
        std::string extra;
        if (std::cin >> extra) {
            throw std::runtime_error("после описания всех животных найдены лишние данные");
        }
        if (std::cin.bad()) {
            throw std::runtime_error("не удалось дочитать входные данные");
        }
    }

    for (int turn = 0; turn < turns; ++turn) {
        // Сначала двигаются все живые животные.
        for (const auto& animal : animals) {
            if (animal->isAlive()) {
                animal->move(width, height);
            }
        }

        // После движения проверяем встречи.
        feedAnimals(animals);

        // Затем стареют животные, которые остались живы.
        for (const auto& animal : animals) {
            animal->growOlder();
        }

        // После старения животные, которые могут, дают потомство.
        reproduceAnimals(animals);

        // После размножения проверяем максимальный возраст.
        for (const auto& animal : animals) {
            animal->checkOldAge();
        }

        removeDeadAnimals(animals);
    }

    struct Cell {
        std::size_t prey = 0;
        std::size_t predators = 0;
    };
    std::vector<std::vector<Cell>> field(height, std::vector<Cell>(width));
    for (const auto& animal : animals) {
        Cell& cell = field[animal->getY()][animal->getX()];
        if (animal->isPredator()) {
            ++cell.predators;
        } else {
            ++cell.prey;
        }
    }

    if (interactive) {
        std::cout << "\nИтоговое поле после " << turns << " ходов\n"
                     "* — пустая клетка, +число — жертвы, -число — хищники.\n";
    }
    for (const auto& row : field) {
        bool first = true;
        for (const Cell& cell : row) {
            if (!first) {
                std::cout << ' ';
            }
            first = false;
            if (cell.prey > 0) {
                std::cout << '+' << cell.prey;
            }
            if (cell.predators > 0) {
                std::cout << '-' << cell.predators;
            }
            if (cell.prey == 0 && cell.predators == 0) {
                std::cout << '*';
            }
        }
        std::cout << '\n';
    }
}

}  // namespace

int main(int argc, char* argv[]) {
    bool interactive = isatty(STDIN_FILENO) != 0;
    if (argc > 1) {
        if (argc != 2 || (std::string_view(argv[1]) != "--interactive" &&
                          std::string_view(argv[1]) != "--batch")) {
            std::cerr << "Ошибка: используйте ./build/lab5 [--interactive | --batch].\n";
            return 1;
        }
        interactive = std::string_view(argv[1]) == "--interactive";
    }

    try {
        runSimulation(interactive);
    } catch (const std::bad_alloc&) {
        std::cerr << "Ошибка: недостаточно памяти. Уменьшите поле, число животных или ходов.\n";
        return 1;
    } catch (const std::length_error&) {
        std::cerr << "Ошибка: размер поля или число животных слишком велико.\n";
        return 1;
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << ".\n";
        return 1;
    }
}
