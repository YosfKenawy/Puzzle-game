CXX ?= g++
WARNINGS ?= -Wall -Wextra

.PHONY: all mind_maze clean

all: mind_maze

mind_maze:
	cd mind_maze && $(CXX) -std=c++17 $(WARNINGS) -Isrc src/main.cpp src/core/*.cpp src/app/*.cpp src/games/*/*.cpp -o mind_maze_app

clean:
	rm -f mind_maze/mind_maze_app
