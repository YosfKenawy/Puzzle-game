#include "games/sudoku/sudoku.h"

#include <iostream>
#include <memory>

#include "core/input_validator.h"
#include "core/player.h"
#include "games/sudoku/sudoku_level.h"

Sudoku::Sudoku() : Game("sudoku", "Sudoku") {}

int Sudoku::Attempts() const { return kSudokuAttempts; }

std::string Sudoku::HowToPlay() const {
  return "fill every row, column and 3x3 box with 1-9. "
         "Enter row col value (0 clears a cell).";
}

LevelPtr Sudoku::CreateLevel(Difficulty difficulty) const {
  return std::make_unique<SudokuLevel>(difficulty);
}

LevelPtr Sudoku::LoadLevel(const Json& json, Difficulty difficulty) const {
  auto level = std::make_unique<SudokuLevel>(difficulty);
  level->FromJson(json);
  return level;
}

PlayResult Sudoku::Play(Difficulty difficulty, Player& player) {
  Level* level = player.Slot(key_, difficulty);
  if (level == nullptr) {
    player.SetSlot(key_, difficulty, CreateLevel(difficulty));
    level = player.Slot(key_, difficulty);
  }
  auto* sudoku_level = dynamic_cast<SudokuLevel*>(level);

  level->timer().Start();
  player.AutoSave();

  while (true) {
    level->Display();

    std::string text;
    InputResult input = InputValidator::ReadLevelInput(&text);

    if (input == InputResult::kInvalid) {
      std::cout << "Invalid input, try again.\n";
      continue;
    }

    if (input == InputResult::kRules) {
      ShowRules();
      continue;
    }

    if (input == InputResult::kSaveQuit) {
      level->timer().Stop();
      player.AutoSave();
      return {LevelOutcome::kSavedAndQuit, level->timer().seconds()};
    }

    if (input == InputResult::kReset) {
      level->Reset();
    } else if (input == InputResult::kHint) {
      if (level->hints_left() == 0) {
        std::cout << "No hints left.\n";
        continue;
      }
      level->UseHint();
    } else {
      sudoku_level->Place(text);
    }

    if (level->IsSolved()) {
      level->timer().Stop();
      const int seconds = level->timer().seconds();
      std::cout << "\nSolved! Time: " << level->timer().Format() << "\n";
      player.ClearSlot(key_, difficulty);
      return {LevelOutcome::kSolved, seconds};
    }

    if (level->IsOutOfAttempts()) {
      level->timer().Stop();
      const int seconds = level->timer().seconds();
      std::cout << "\nOut of attempts!\n";
      player.ClearSlot(key_, difficulty);
      return {LevelOutcome::kFailed, seconds};
    }

    player.AutoSave();
  }
}
