CXX = c++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -g

SOURCES = main.cpp Animal.cpp Prey.cpp Predator.cpp Feeding.cpp Reproduction.cpp
TARGET = build/lab5

all: $(TARGET)

$(TARGET): $(SOURCES) Animal.h Prey.h Predator.h Feeding.h Reproduction.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build

.PHONY: all run clean
