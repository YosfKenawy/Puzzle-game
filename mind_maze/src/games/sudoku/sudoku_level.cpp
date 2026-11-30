#include "games/sudoku/sudoku_level.h"

#include <algorithm>
#include <iostream>
#include <numeric>
#include <random>
#include <sstream>
#include <vector>

#include "core/json_helpers.h"

namespace {

int HolesForDifficulty(Difficulty difficulty) {
  switch (difficulty) {
    case Difficulty::kEasy:
      return 30;
    case Difficulty::kMedium:
      return 40;
    case Difficulty::kHard:
      return 50;
  }
  return 40;
}

class SudokuSolver {
 public:
  static bool Solve(SudokuBoard& board) {
    int row = 0;
    int col = 0;
    if (!board.FindEmpty(&row, &col)) return true;
    for (int value = 1; value <= 9; ++value) {
      if (board.CanPlace(row, col, value)) {
        board.Set(row, col, value);
        if (Solve(board)) return true;
        board.Set(row, col, 0);
      }
    }
    return false;
  }
};

class SudokuGenerator {
 public:
  SudokuBoard Create(int holes) {
    SudokuBoard board;
    FillRandom(board);

    std::vector<int> cells(81);
    std::iota(cells.begin(), cells.end(), 0);
    std::shuffle(cells.begin(), cells.end(), rng_);
    for (int i = 0; i < holes; ++i) {
      board.Set(cells[i] / 9, cells[i] % 9, 0);
    }
    board.LockClues();
    return board;
  }

 private:
  bool FillRandom(SudokuBoard& board) {
    int row = 0;
    int col = 0;
    if (!board.FindEmpty(&row, &col)) return true;

    std::vector<int> digits(9);
    std::iota(digits.begin(), digits.end(), 1);
    std::shuffle(digits.begin(), digits.end(), rng_);
    for (int value : digits) {
      if (board.CanPlace(row, col, value)) {
        board.Set(row, col, value);
        if (FillRandom(board)) return true;
        board.Set(row, col, 0);
      }
    }
    return false;
  }

  std::mt19937 rng_{std::random_device{}()};
};

SudokuBoard GenerateBoard(Difficulty difficulty) {
  SudokuGenerator generator;
  return generator.Create(HolesForDifficulty(difficulty));
}

}  // namespace

SudokuLevel::SudokuLevel(Difficulty difficulty)
    : Level(difficulty, kSudokuAttempts), board_(GenerateBoard(difficulty)) {}

void SudokuLevel::Place(const std::string& text) {
  std::istringstream input(text);
  int row = 0;
  int col = 0;
  int value = 0;
  if (!(input >> row >> col >> value)) {
    std::cout << "Usage: <row> <col> <value> (0 clears a cell)\n";
    return;
  }

  --row;
  --col;
  if (row < 0 || row > 8 || col < 0 || col > 8 || value < 0 || value > 9) {
    std::cout << "Row/col must be 1-9 and value 0-9.\n";
    if (attempts_left_ > 0) --attempts_left_;
    return;
  }
  if (board_.IsFixed(row, col)) {
    std::cout << "That cell is part of the puzzle.\n";
    if (attempts_left_ > 0) --attempts_left_;
    return;
  }
  if (value != 0 && !board_.CanPlace(row, col, value)) {
    std::cout << "Invalid move: conflicts with row, column or box.\n";
    if (attempts_left_ > 0) --attempts_left_;
    return;
  }
  board_.Set(row, col, value);
}

void SudokuLevel::UseHint() {
  if (hints_left_ <= 0) return;

  SudokuBoard solved = board_;
  if (!SudokuSolver::Solve(solved)) {
    std::cout << "No solution from here. Clear some of your numbers.\n";
    return;
  }

  int row = 0;
  int col = 0;
  if (!board_.FindEmpty(&row, &col)) return;

  const int value = solved.Get(row, col);
  board_.Set(row, col, value);
  --hints_left_;
  std::cout << "Hint: row " << row + 1 << ", col " << col + 1 << " = " << value
            << "\n";
}

void SudokuLevel::Reset() {
  RefillCounters();
  board_ = GenerateBoard(difficulty_);
}

void SudokuLevel::Display() const {
  std::cout << "\nDifficulty - " << DifficultyName(difficulty_)
            << "     time: " << timer_.Format() << "\n";
  std::cout << "Hints left: " << hints_left_ << "/"
            << HintsForDifficulty(difficulty_) << "\n";
  std::cout << "Attempts left: " << attempts_left_ << "/" << max_attempts_
            << "\n";
  board_.Print();
  std::cout << "\nEnter: row col value (0 clears)   "
               "R=Reset H=Hint  I=Rules  S=Save & Quit\n";
}

bool SudokuLevel::IsSolved() const { return board_.IsSolved(); }

bool SudokuLevel::IsOutOfAttempts() const { return attempts_left_ <= 0; }

Json SudokuLevel::ToJson() const {
  return "{\"board\":\"" + board_.ToString() + "\",\"fixed\":\"" +
         board_.FixedString() + "\",\"hintsLeft\":" +
         std::to_string(hints_left_) +
         ",\"attemptsLeft\":" + std::to_string(attempts_left_) +
         ",\"seconds\":" + std::to_string(timer_.seconds()) + "}";
}

void SudokuLevel::FromJson(const Json& json) {
  const std::string board = JsonGetString(json, "board");
  const std::string fixed = JsonGetString(json, "fixed");
  if (!board_.FromStrings(board, fixed)) {
    board_ = GenerateBoard(difficulty_);
    RefillCounters();
    return;
  }

  hints_left_ = JsonGetInt(json, "hintsLeft");
  attempts_left_ = JsonGetInt(json, "attemptsLeft");
  if (hints_left_ < 0 || hints_left_ > HintsForDifficulty(difficulty_)) {
    hints_left_ = HintsForDifficulty(difficulty_);
  }
  if (attempts_left_ <= 0 || attempts_left_ > max_attempts_) {
    attempts_left_ = max_attempts_;
  }
  timer_.set_seconds(std::max(0, JsonGetInt(json, "seconds")));
}
