#pragma once

#include <string>

#include "core/level.h"
#include "games/sudoku/sudoku_board.h"

constexpr int kSudokuAttempts = 6;

class SudokuLevel : public Level {
 public:
  explicit SudokuLevel(Difficulty difficulty);

  void Place(const std::string& text);

  void UseHint() override;
  void Reset() override;
  void Display() const override;
  bool IsSolved() const override;
  bool IsOutOfAttempts() const override;
  Json ToJson() const override;
  void FromJson(const Json& json) override;

 private:
  SudokuBoard board_;
};
