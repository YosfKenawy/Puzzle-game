#pragma once

#include <string>

#include "core/level.h"
#include "games/sudoku/sudoku_board.h"

using namespace std;

constexpr int sudokuAttempts = 6;

class SudokuLevel : public Level {
public:
	explicit SudokuLevel(Difficulty difficulty);

	void place(const string& text);

	void useHint() override;
	void reset() override;
	void display() const override;
	bool isSolved() const override;
	bool isOutOfAttempts() const override;
	Json toJson() const override;
	void fromJson(const Json& json) override;

private:
	SudokuBoard board_;
};
