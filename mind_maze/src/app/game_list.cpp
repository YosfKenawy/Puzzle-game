#include "app/game_list.h"

#include <memory>

#include "games/sudoku/sudoku.h"
#include "games/word_scramble/word_scramble.h"

using namespace std;

GameList createAllGames() {
	GameList games;
	games.push_back(make_unique<WordScramble>());
	games.push_back(make_unique<Sudoku>());
	return games;
}
