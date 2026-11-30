#include "games/word_scramble/word_scramble_level.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "core/json_helpers.h"

using namespace std;

namespace {

string toLower(string text) {
	for (char& c : text) {
		c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
	}
	return text;
}

vector<string> loadWords(const string& path) {
	ifstream file(path);
	vector<string> words;
	string line;
	while (getline(file, line)) {
		if (!line.empty()) words.push_back(toLower(line));
	}
	return words;
}

const vector<string>& wordsForDifficulty(Difficulty difficulty) {
	static const vector<string> Easy =
		loadWords("data/words_easy.txt");
	static const vector<string> Medium =
		loadWords("data/words_medium.txt");
	static const vector<string> Hard =
		loadWords("data/words_hard.txt");
	switch (difficulty) {
		case Difficulty::Easy:
			return Easy;
		case Difficulty::Medium:
			return Medium;
		case Difficulty::Hard:
			return Hard;
	}
	return Easy;
}

const vector<string>& fallbackWords() {
	static const vector<string> fallback = {"apple", "plane", "house",
		"chair", "bread", "river"};
	return fallback;
}

}

WordScrambleLevel::WordScrambleLevel(Difficulty difficulty)
	: Level(difficulty, wordScrambleAttempts), solved_(false) {
	pickNewWord();
}

bool WordScrambleLevel::guess(const string& answer) {
	if (toLower(answer) == word_) {
		solved_ = true;
		return true;
	}
	if (attempts_left_ > 0) --attempts_left_;
	return false;
}

const string& WordScrambleLevel::word() const { return word_; }

void WordScrambleLevel::useHint() {
	if (hints_left_ <= 0) return;
	--hints_left_;
}

void WordScrambleLevel::reset() {
	refillCounters();
	solved_ = false;
	pickNewWord();
}

void WordScrambleLevel::display() const {
	cout << "\nDifficulty - " << difficultyName(difficulty_)
		<< "     time: " << timer_.format() << "\n";
	cout << "Hints left: " << hints_left_ << "/"
		<< hintsForDifficulty(difficulty_) << "\n";
	cout << "Attempts: " << (max_attempts_ - attempts_left_) << "/"
		<< max_attempts_ << "\n";
	cout << "Scrambled:";
	for (char c : scrambled_) {
		cout << " " << static_cast<char>(toupper(
			static_cast<unsigned char>(c)));
	}
	cout << "\n\nR=Reset H=Hint  I=Rules  S=Save & Quit\n";
}

bool WordScrambleLevel::isSolved() const { return solved_; }

bool WordScrambleLevel::isOutOfAttempts() const { return attempts_left_ <= 0; }

Json WordScrambleLevel::toJson() const {
	return "{\"word\":\"" + word_ + "\",\"scrambled\":\"" + scrambled_ +
		"\",\"hintsLeft\":" + to_string(hints_left_) +
		",\"attemptsLeft\":" + to_string(attempts_left_) +
		",\"seconds\":" + to_string(timer_.seconds()) + "}";
}

void WordScrambleLevel::fromJson(const Json& json) {
	word_ = jsonGetString(json, "word");
	scrambled_ = jsonGetString(json, "scrambled");
	hints_left_ = jsonGetInt(json, "hintsLeft");
	attempts_left_ = jsonGetInt(json, "attemptsLeft");
	timer_.setSeconds(jsonGetInt(json, "seconds"));
	solved_ = false;
}

void WordScrambleLevel::pickNewWord() {
	static mt19937 engine{random_device{}()};

	const vector<string>& loaded = wordsForDifficulty(difficulty_);
	const vector<string>& words =
		loaded.empty() ? fallbackWords() : loaded;

	word_ = words[engine() % words.size()];
	scrambled_ = word_;
	if (word_.size() > 1) {
		do {
			shuffle(scrambled_.begin(), scrambled_.end(), engine);
		} while (scrambled_ == word_);
	}
}
