#include "app/game_menu.h"
#include <cctype>
#include <iomanip>
#include <iostream>
#include "core/input_validator.h"
#include "core/timer.h"

using namespace std;

namespace {

string toUpper(string text) {
	for (char& c : text) {
		c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
	}
	return text;
}

}

GameMenu::GameMenu(Game& game, HighScores& high_scores)
	: game_(game), high_scores_(high_scores) {}

void GameMenu::show(Player& player) {
	while (true) {
		cout << "\n=== " << toUpper(game_.name()) << " ===\n";
		for (size_t i = 0; i < 3; ++i) {
			Difficulty difficulty = allDifficulties[i];
			cout << (i + 1) << ". " << difficultyName(difficulty) << " Level";
			if (player.slot(game_.key(), difficulty) != nullptr) {
				cout << "   [In progress]";
			}
			cout << "\n";
		}
		cout << "4. High Scores\n5. Rules & Scoring\n6. Back\n";

		int choice = InputValidator::readMenuChoice(1, 6);
		if (choice >= 1 && choice <= 3) {
			playDifficulty(player, allDifficulties[choice - 1]);
		} else if (choice == 4) {
			showHighScores();
		} else if (choice == 5) {
			game_.showRules();
		} else {
			return;
		}
	}
}

void GameMenu::playDifficulty(Player& player, Difficulty difficulty) {
	while (true) {
		if (player.slot(game_.key(), difficulty) != nullptr) {
			cout << "\nYou have a saved Level (" << difficultyName(difficulty)
				<< ").\n";
			int choice = askContinueOrNew();
			if (choice == 3) return;
			if (choice == 2) {
				player.clearSlot(game_.key(), difficulty);
				player.autoSave();
			}
		}

		PlayResult result = game_.play(difficulty, player);
		player.autoSave();
		if (result.outcome == LevelOutcome::SavedAndQuit) return;

		if (result.outcome == LevelOutcome::Solved) {
			high_scores_.recordSolve(game_.key(), difficulty, player.name(),
				result.seconds);
			const ScoreEntry* entry =
				high_scores_.find(game_.key(), difficulty, player.name());
			if (entry != nullptr) {
				cout << "Levels solved (" << difficultyName(difficulty)
					<< "): " << entry->solved()
					<< "   Average time: " << HighScores::formatAverage(*entry)
					<< "\n";
			}
		}

		int choice = game_.playAgainMenu();
		if (choice == 3) return;
		if (choice == 2) difficulty = askDifficulty();
	}
}

void GameMenu::showHighScores() const {
	while (true) {
		cout << "\n=== " << toUpper(game_.name()) << " - HIGH SCORES ===\n"
			<< "1. Easy\n2. Medium\n3. Hard\n4. Overall\n5. Back\n";
		int choice = InputValidator::readMenuChoice(1, 5);
		if (choice >= 1 && choice <= 3) {
			high_scores_.show(game_, allDifficulties[choice - 1]);
		} else if (choice == 4) {
			high_scores_.showOverall(game_);
		} else {
			return;
		}
	}
}

int GameMenu::askContinueOrNew() const {
	cout << "1. Continue\n2. Start new (erases the saved Level)\n3. Back\n";
	return InputValidator::readMenuChoice(1, 3);
}

Difficulty GameMenu::askDifficulty() const {
	cout << "\n1. Easy\n2. Medium\n3. Hard\n";
	return allDifficulties[InputValidator::readMenuChoice(1, 3) - 1];
}
