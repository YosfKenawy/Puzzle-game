#include "app/main_menu.h"

#include <iomanip>
#include <iostream>

#include "core/input_validator.h"

using namespace std;

MainMenu::MainMenu(const GameList& games) : games_(games) {}

string MainMenu::statusOf(const Game& game, const Player& player) const {
	return player.hasSavedLevel(game.key()) ? "[In progress]" : "[New]";
}

int MainMenu::show(const Player& player) const {
	cout << "\n=== MIND MAZE ===\n";
	for (size_t i = 0; i < games_.size(); ++i) {
		cout << (i + 1) << ". " << left << setw(18)
			<< games_[i]->name() << statusOf(*games_[i], player) << "\n";
	}
	cout << "0. Exit\n";
	return InputValidator::readMenuChoice(0, static_cast<int>(games_.size()));
}
