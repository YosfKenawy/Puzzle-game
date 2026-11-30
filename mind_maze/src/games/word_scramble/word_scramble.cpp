#include "games/word_scramble/word_scramble.h"

#include <iostream>
#include <memory>

#include "core/input_validator.h"
#include "core/player.h"
#include "games/word_scramble/word_scramble_level.h"

using namespace std;

WordScramble::WordScramble() : Game("wordscramble", "Word Scramble") {}

int WordScramble::attempts() const { return wordScrambleAttempts; }

string WordScramble::howToPlay() const {
	return "unscramble the letters to form a word.";
}

LevelPtr WordScramble::createLevel(Difficulty difficulty) const {
	return make_unique<WordScrambleLevel>(difficulty);
}

LevelPtr WordScramble::loadLevel(const Json& json, Difficulty difficulty) const {
	auto level = make_unique<WordScrambleLevel>(difficulty);
	level->fromJson(json);
	return level;
}

PlayResult WordScramble::play(Difficulty difficulty, Player& player) {
	Level* level = player.slot(key_, difficulty);
	if (level == nullptr) {
		player.setSlot(key_, difficulty, createLevel(difficulty));
		level = player.slot(key_, difficulty);
	}
	auto* word_level = dynamic_cast<WordScrambleLevel*>(level);

	level->timer().start();
	player.autoSave();

	while (true) {
		level->display();

		string text;
		InputResult input = InputValidator::readLevelInput(&text);

		if (input == InputResult::Invalid) {
			cout << "Invalid input, try again.\n";
			continue;
		}

		if (input == InputResult::Rules) {
			showRules();
			continue;
		}

		if (input == InputResult::SaveQuit) {
			level->timer().stop();
			player.autoSave();
			return {LevelOutcome::SavedAndQuit, level->timer().seconds()};
		}

		if (input == InputResult::Reset) {
			level->reset();
		} else if (input == InputResult::Hint) {
			if (level->hints_left() == 0) {
				cout << "No hints left.\n";
				continue;
			}
			level->useHint();
		} else {
			word_level->guess(text);
		}

		if (level->isSolved()) {
			level->timer().stop();
			int seconds = level->timer().seconds();
			cout << "\nSolved! Time: " << level->timer().format() << "\n";
			player.clearSlot(key_, difficulty);
			return {LevelOutcome::Solved, seconds};
		}

		if (level->isOutOfAttempts()) {
			level->timer().stop();
			int seconds = level->timer().seconds();
			cout << "\nOut of attempts! The word was: " << word_level->word()
				<< "\n";
			player.clearSlot(key_, difficulty);
			return {LevelOutcome::Failed, seconds};
		}

		player.autoSave();
	}
}
