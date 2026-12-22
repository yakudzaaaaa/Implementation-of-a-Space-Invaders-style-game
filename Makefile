CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Iinclude -IC:/SFML/include
SFML_LIBS = -LC:/SFML/lib -lsfml-graphics -lsfml-window -lsfml-system

SRCS = $(wildcard src/*.cpp)
OBJS = $(patsubst src/%.cpp,build/%.o,$(SRCS))
TARGET = game.exe

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) $(SFML_LIBS) -o $@

build/%.o: src/%.cpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build:
	mkdir -p build

copy-dll:
	cp /c/SFML/bin/sfml-graphics-2.dll /c/SFML/bin/sfml-window-2.dll /c/SFML/bin/sfml-system-2.dll .

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build src/*.o $(TARGET)

.PHONY: all clean run copy-dll