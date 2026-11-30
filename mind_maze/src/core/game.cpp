#include "core/game.h"

#include <iostream>

#include "core/input_validator.h"

using namespace std;

Game::Game(const string& key, const string& name)
	: key_(key), name_(name) {}

void Game::showRules() const {
	cout << "\n=== " << name_ << " - RULES & SCORING ===\n";
	cout << "How to play: " << howToPlay() << "\n";
	cout << "Attempts Allowed: " << attempts() << "\n";
	cout << "Hints per Difficulty: " << hintsForDifficulty(Difficulty::Easy)
		<< " (easy) / " << hintsForDifficulty(Difficulty::Medium)
		<< " (medium) / " << hintsForDifficulty(Difficulty::Hard)
		<< " (hard)\n";
	cout << "Ranking: most Levels solved, then lowest average time.\n\n";
}

int Game::playAgainMenu() const {
	cout << "\n1. Play again (same difficulty)\n"
		<< "2. Change difficulty\n"
		<< "3. Back to game menu\n";
	return InputValidator::readMenuChoice(1, 3);
}
