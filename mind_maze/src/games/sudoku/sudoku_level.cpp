#include "games/sudoku/sudoku_level.h"

#include <algorithm>
#include <iostream>
#include <numeric>
#include <random>
#include <sstream>
#include <vector>

#include "core/json_helpers.h"

using namespace std;

namespace {

int holesForDifficulty(Difficulty difficulty) {
	switch (difficulty) {
		case Difficulty::Easy:
			return 30;
		case Difficulty::Medium:
			return 40;
		case Difficulty::Hard:
			return 50;
	}
	return 40;
}

class SudokuSolver {
public:
	static bool solve(SudokuBoard& board) {
		int row = 0;
		int col = 0;
		if (!board.findEmpty(&row, &col)) return true;
		for (int value = 1; value <= 9; ++value) {
			if (board.canPlace(row, col, value)) {
				board.set(row, col, value);
				if (solve(board)) return true;
				board.set(row, col, 0);
			}
		}
		return false;
	}
};

class SudokuGenerator {
public:
	SudokuBoard create(int holes) {
		SudokuBoard board;
		fillRandom(board);

		vector<int> cells(81);
		iota(cells.begin(), cells.end(), 0);
		shuffle(cells.begin(), cells.end(), rng_);
		for (int i = 0; i < holes; ++i) {
			board.set(cells[i] / 9, cells[i] % 9, 0);
		}
		board.lockClues();
		return board;
	}

private:
	bool fillRandom(SudokuBoard& board) {
		int row = 0;
		int col = 0;
		if (!board.findEmpty(&row, &col)) return true;

		vector<int> digits(9);
		iota(digits.begin(), digits.end(), 1);
		shuffle(digits.begin(), digits.end(), rng_);
		for (int value : digits) {
			if (board.canPlace(row, col, value)) {
				board.set(row, col, value);
				if (fillRandom(board)) return true;
				board.set(row, col, 0);
			}
		}
		return false;
	}

	mt19937 rng_{random_device{}()};
};

SudokuBoard generateBoard(Difficulty difficulty) {
	SudokuGenerator generator;
	return generator.create(holesForDifficulty(difficulty));
}

}  // namespace

SudokuLevel::SudokuLevel(Difficulty difficulty)
	: Level(difficulty, sudokuAttempts), board_(generateBoard(difficulty)) {}

void SudokuLevel::place(const string& text) {
	istringstream input(text);
	int row = 0;
	int col = 0;
	int value = 0;
	if (!(input >> row >> col >> value)) {
		cout << "Usage: <row> <col> <value> (0 clears a cell)\n";
		return;
	}

	--row;
	--col;
	if (row < 0 || row > 8 || col < 0 || col > 8 || value < 0 || value > 9) {
		cout << "Row/col must be 1-9 and value 0-9.\n";
		if (attempts_left_ > 0) --attempts_left_;
		return;
	}
	if (board_.isFixed(row, col)) {
		cout << "That cell is part of the puzzle.\n";
		if (attempts_left_ > 0) --attempts_left_;
		return;
	}
	if (value != 0 && !board_.canPlace(row, col, value)) {
		cout << "Invalid move: conflicts with row, column or box.\n";
		if (attempts_left_ > 0) --attempts_left_;
		return;
	}
	board_.set(row, col, value);
}

void SudokuLevel::useHint() {
	if (hints_left_ <= 0) return;

	SudokuBoard solved = board_;
	if (!SudokuSolver::solve(solved)) {
		cout << "No solution from here. Clear some of your numbers.\n";
		return;
	}

	int row = 0;
	int col = 0;
	if (!board_.findEmpty(&row, &col)) return;

	const int value = solved.get(row, col);
	board_.set(row, col, value);
	--hints_left_;
	cout << "Hint: row " << row + 1 << ", col " << col + 1 << " = " << value
		<< "\n";
}

void SudokuLevel::reset() {
	refillCounters();
	board_ = generateBoard(difficulty_);
}

void SudokuLevel::display() const {
	cout << "\nDifficulty - " << difficultyName(difficulty_)
		<< "     time: " << timer_.format() << "\n";
	cout << "Hints left: " << hints_left_ << "/"
		<< hintsForDifficulty(difficulty_) << "\n";
	cout << "Attempts left: " << attempts_left_ << "/" << max_attempts_
		<< "\n";
	board_.print();
	cout << "\nEnter: row col value (0 clears)   "
		"R=Reset H=Hint  I=Rules  S=Save & Quit\n";
}

bool SudokuLevel::isSolved() const { return board_.isSolved(); }

bool SudokuLevel::isOutOfAttempts() const { return attempts_left_ <= 0; }

Json SudokuLevel::toJson() const {
	return "{\"board\":\"" + board_.toString() + "\",\"fixed\":\"" +
		board_.fixedString() + "\",\"hintsLeft\":" +
		to_string(hints_left_) +
		",\"attemptsLeft\":" + to_string(attempts_left_) +
		",\"seconds\":" + to_string(timer_.seconds()) + "}";
}

void SudokuLevel::fromJson(const Json& json) {
	const string board = jsonGetString(json, "board");
	const string fixed = jsonGetString(json, "fixed");
	if (!board_.fromStrings(board, fixed)) {
		board_ = generateBoard(difficulty_);
		refillCounters();
		return;
	}

	hints_left_ = jsonGetInt(json, "hintsLeft");
	attempts_left_ = jsonGetInt(json, "attemptsLeft");
	if (hints_left_ < 0 || hints_left_ > hintsForDifficulty(difficulty_)) {
		hints_left_ = hintsForDifficulty(difficulty_);
	}
	if (attempts_left_ <= 0 || attempts_left_ > max_attempts_) {
		attempts_left_ = max_attempts_;
	}
	timer_.setSeconds(max(0, jsonGetInt(json, "seconds")));
}
