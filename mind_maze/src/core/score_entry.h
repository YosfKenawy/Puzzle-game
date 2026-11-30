#pragma once

#include <string>

using namespace std;

class ScoreEntry {
public:
	ScoreEntry(const string& name, int solved, int total_seconds);

	const string& name() const;
	int solved() const;
	int total_seconds() const;

	double averageSeconds() const;
	void addSolve(int seconds);

private:
	string name_;
	int solved_;
	int total_seconds_;
};
