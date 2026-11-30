#include "core/level.h"

using namespace std;

Level::Level(Difficulty difficulty, int max_attempts)
	: difficulty_(difficulty),
	max_attempts_(max_attempts),
	hints_left_(hintsForDifficulty(difficulty)),
	attempts_left_(max_attempts) {}

void Level::refillCounters() {
	hints_left_ = hintsForDifficulty(difficulty_);
	attempts_left_ = max_attempts_;
	timer_.setSeconds(0);
}
