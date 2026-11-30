#pragma once

#include <string>

#include "core/level.h"

using namespace std;

constexpr int wordScrambleAttempts = 6;

class WordScrambleLevel : public Level {
public:
	explicit WordScrambleLevel(Difficulty difficulty);

	bool guess(const string& answer);
	const string& word() const;

	void useHint() override;
	void reset() override;
	void display() const override;
	bool isSolved() const override;
	bool isOutOfAttempts() const override;
	Json toJson() const override;
	void fromJson(const Json& json) override;

private:
	void pickNewWord();

	string word_;
	string scrambled_;
	bool solved_;
};
