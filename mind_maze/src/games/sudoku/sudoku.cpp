#include "games/sudoku/sudoku.h"

#include <iostream>
#include <memory>

#include "core/input_validator.h"
#include "core/player.h"
#include "games/sudoku/sudoku_level.h"

using namespace std;

Sudoku::Sudoku() : Game("sudoku", "Sudoku") {}

int Sudoku::attempts() const { return sudokuAttempts; }

string Sudoku::howToPlay() const {
	return "fill every row, column and 3x3 box with 1-9. "
		"Enter row col value (0 clears a cell).";
}

LevelPtr Sudoku::createLevel(Difficulty difficulty) const {
	return make_unique<SudokuLevel>(difficulty);
}

LevelPtr Sudoku::loadLevel(const Json& json, Difficulty difficulty) const {
	auto level = make_unique<SudokuLevel>(difficulty);
	level->fromJson(json);
	return level;
}

PlayResult Sudoku::play(Difficulty difficulty, Player& player) {
	Level* level = player.slot(key_, difficulty);
	if (level == nullptr) {
		player.setSlot(key_, difficulty, createLevel(difficulty));
		level = player.slot(key_, difficulty);
	}
	auto* sudoku_level = dynamic_cast<SudokuLevel*>(level);

	level->timer().start();
	player.autoSave();

	while (true) {
		level->display();

		string text;
		InputResult input = InputValidator::readLevelInput(&text);

		if (input == InputResult::Invalid) {
			cout << "Invalid input, try again.\n";
			continue;
		}

		if (input == InputResult::Rules) {
			showRules();
			continue;
		}

		if (input == InputResult::SaveQuit) {
			level->timer().stop();
			player.autoSave();
			return {LevelOutcome::SavedAndQuit, level->timer().seconds()};
		}

		if (input == InputResult::Reset) {
			level->reset();
		} else if (input == InputResult::Hint) {
			if (level->hints_left() == 0) {
				cout << "No hints left.\n";
				continue;
			}
			level->useHint();
		} else {
			sudoku_level->place(text);
		}

		if (level->isSolved()) {
			level->timer().stop();
			const int seconds = level->timer().seconds();
			cout << "\nSolved! Time: " << level->timer().format() << "\n";
			player.clearSlot(key_, difficulty);
			return {LevelOutcome::Solved, seconds};
		}

		if (level->isOutOfAttempts()) {
			level->timer().stop();
			const int seconds = level->timer().seconds();
			cout << "\nOut of attempts!\n";
			player.clearSlot(key_, difficulty);
			return {LevelOutcome::Failed, seconds};
		}

		player.autoSave();
	}
}
