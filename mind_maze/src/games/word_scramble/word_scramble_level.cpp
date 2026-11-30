#include "games/word_scramble/word_scramble_level.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "core/json_helpers.h"

namespace {

std::string ToLower(std::string text) {
  for (char& c : text) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }
  return text;
}

std::vector<std::string> LoadWords(const std::string& path) {
  std::ifstream file(path);
  std::vector<std::string> words;
  std::string line;
  while (std::getline(file, line)) {
    if (!line.empty()) words.push_back(ToLower(line));
  }
  return words;
}

const std::vector<std::string>& WordsForDifficulty(Difficulty difficulty) {
  static const std::vector<std::string> kEasy =
      LoadWords("data/words_easy.txt");
  static const std::vector<std::string> kMedium =
      LoadWords("data/words_medium.txt");
  static const std::vector<std::string> kHard =
      LoadWords("data/words_hard.txt");
  switch (difficulty) {
    case Difficulty::kEasy:
      return kEasy;
    case Difficulty::kMedium:
      return kMedium;
    case Difficulty::kHard:
      return kHard;
  }
  return kEasy;
}

const std::vector<std::string>& FallbackWords() {
  static const std::vector<std::string> kWords = {"apple", "plane", "house",
                                                  "chair", "bread", "river"};
  return kWords;
}

}

WordScrambleLevel::WordScrambleLevel(Difficulty difficulty)
    : Level(difficulty, kWordScrambleAttempts), solved_(false) {
  PickNewWord();
}

bool WordScrambleLevel::Guess(const std::string& answer) {
  if (ToLower(answer) == word_) {
    solved_ = true;
    return true;
  }
  if (attempts_left_ > 0) --attempts_left_;
  return false;
}

const std::string& WordScrambleLevel::word() const { return word_; }

void WordScrambleLevel::UseHint() {
  if (hints_left_ <= 0) return;
  --hints_left_;
}

void WordScrambleLevel::Reset() {
  RefillCounters();
  solved_ = false;
  PickNewWord();
}

void WordScrambleLevel::Display() const {
  std::cout << "\nDifficulty - " << DifficultyName(difficulty_)
            << "     time: " << timer_.Format() << "\n";
  std::cout << "Hints left: " << hints_left_ << "/"
            << HintsForDifficulty(difficulty_) << "\n";
  std::cout << "Attempts: " << (max_attempts_ - attempts_left_) << "/"
            << max_attempts_ << "\n";
  std::cout << "Scrambled:";
  for (char c : scrambled_) {
    std::cout << " " << static_cast<char>(std::toupper(
                            static_cast<unsigned char>(c)));
  }
  std::cout << "\n\nR=Reset H=Hint  I=Rules  S=Save & Quit\n";
}

bool WordScrambleLevel::IsSolved() const { return solved_; }

bool WordScrambleLevel::IsOutOfAttempts() const { return attempts_left_ <= 0; }

Json WordScrambleLevel::ToJson() const {
  return "{\"word\":\"" + word_ + "\",\"scrambled\":\"" + scrambled_ +
         "\",\"hintsLeft\":" + std::to_string(hints_left_) +
         ",\"attemptsLeft\":" + std::to_string(attempts_left_) +
         ",\"seconds\":" + std::to_string(timer_.seconds()) + "}";
}

void WordScrambleLevel::FromJson(const Json& json) {
  word_ = JsonGetString(json, "word");
  scrambled_ = JsonGetString(json, "scrambled");
  hints_left_ = JsonGetInt(json, "hintsLeft");
  attempts_left_ = JsonGetInt(json, "attemptsLeft");
  timer_.set_seconds(JsonGetInt(json, "seconds"));
  solved_ = false;
}

void WordScrambleLevel::PickNewWord() {
  static std::mt19937 engine{std::random_device{}()};

  const std::vector<std::string>& loaded = WordsForDifficulty(difficulty_);
  const std::vector<std::string>& words =
      loaded.empty() ? FallbackWords() : loaded;

  word_ = words[engine() % words.size()];
  scrambled_ = word_;
  if (word_.size() > 1) {
    do {
      std::shuffle(scrambled_.begin(), scrambled_.end(), engine);
    } while (scrambled_ == word_);
  }
}
