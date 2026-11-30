#pragma once

#include <string>

using namespace std;

enum class Difficulty { Easy, Medium, Hard };

inline constexpr Difficulty allDifficulties[3] = {
	Difficulty::Easy, Difficulty::Medium, Difficulty::Hard};

enum class InputResult {
	Text,
	Invalid,
	Reset,
	Hint,
	Rules,
	SaveQuit,
};

enum class LevelOutcome {
	Solved,
	Failed,
	SavedAndQuit,
};

struct PlayResult {
	LevelOutcome outcome;
	int seconds;
};

using Json = string;

inline int hintsForDifficulty(Difficulty difficulty) {
	switch (difficulty) {
		case Difficulty::Easy:
			return 3;
		case Difficulty::Medium:
			return 2;
		case Difficulty::Hard:
			return 1;
	}
	return 1;
}

inline string difficultyKey(Difficulty difficulty) {
	switch (difficulty) {
		case Difficulty::Easy:
			return "easy";
		case Difficulty::Medium:
			return "medium";
		case Difficulty::Hard:
			return "hard";
	}
	return "easy";
}

inline string difficultyName(Difficulty difficulty) {
	switch (difficulty) {
		case Difficulty::Easy:
			return "Easy";
		case Difficulty::Medium:
			return "Medium";
		case Difficulty::Hard:
			return "Hard";
	}
	return "Easy";
}
