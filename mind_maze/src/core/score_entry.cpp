#include "core/score_entry.h"

using namespace std;

ScoreEntry::ScoreEntry(const string& name, int solved, int total_seconds)
	: name_(name), solved_(solved), total_seconds_(total_seconds) {}

const string& ScoreEntry::name() const { return name_; }

int ScoreEntry::solved() const { return solved_; }

int ScoreEntry::total_seconds() const { return total_seconds_; }

double ScoreEntry::averageSeconds() const {
	if (solved_ == 0) return 0.0;
	return static_cast<double>(total_seconds_) / solved_;
}

void ScoreEntry::addSolve(int seconds) {
	++solved_;
	total_seconds_ += seconds;
}
