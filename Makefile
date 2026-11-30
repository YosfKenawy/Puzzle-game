CXX ?= g++
WARNINGS ?= -Wall -Wextra

.PHONY: all mind_maze word_scramble sudoku clean

all: mind_maze word_scramble sudoku

mind_maze:
	cd mind_maze && $(CXX) -std=c++17 $(WARNINGS) -Isrc src/main.cpp src/core/*.cpp src/app/*.cpp src/games/*/*.cpp -o mind_maze_app

word_scramble:
	cd word-scramble-game && $(CXX) -std=c++20 $(WARNINGS) game.cpp -o game

sudoku:
	cd standalone/sudoku && $(CXX) -std=c++17 $(WARNINGS) Sudoku.cpp -o sudoku

clean:
	rm -f mind_maze/mind_maze_app word-scramble-game/game standalone/sudoku/sudoku
