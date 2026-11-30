#pragma once

#include <memory>

#include "core/timer.h"
#include "core/types.h"

using namespace std;

class Level {
public:
	virtual ~Level() = default;

	virtual void useHint() = 0;
	virtual void reset() = 0;
	virtual void display() const = 0;
	virtual bool isSolved() const = 0;
	virtual bool isOutOfAttempts() const = 0;
	virtual Json toJson() const = 0;
	virtual void fromJson(const Json& json) = 0;

	Difficulty difficulty() const { return difficulty_; }
	int hints_left() const { return hints_left_; }
	int attempts_left() const { return attempts_left_; }
	Timer& timer() { return timer_; }

protected:
	Level(Difficulty difficulty, int max_attempts);

	void refillCounters();

	Difficulty difficulty_;
	int max_attempts_;
	int hints_left_;
	int attempts_left_;
	Timer timer_;
};

using LevelPtr = unique_ptr<Level>;
