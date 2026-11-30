#include "app/app.h"
#include <iostream>
#include "app/game_list.h"
#include "app/game_menu.h"
#include "core/input_validator.h"

using namespace std;

App::App()
	: games_(createAllGames()),
	save_manager_("saves", games_),
	high_scores_("highscores.json", games_),
	main_menu_(games_) {}

string App::askPlayerName() const { return InputValidator::readName(); }

void App::run() {
	string name = askPlayerName();
	bool is_new_player = !save_manager_.exists(name);

	player_ = save_manager_.load(name);
	player_.setAutoSave([this]() { save_manager_.save(player_); });
	high_scores_.load();
	player_.autoSave();

	cout << (is_new_player ? "Welcome, " : "Welcome back, ") << name
		<< "!\n";

	while (true) {
		int choice = main_menu_.show(player_);
		if (choice == 0) break;
		GameMenu game_menu(*games_[choice - 1], high_scores_);
		game_menu.show(player_);
	}

	player_.autoSave();
	cout << "Goodbye!\n";
}
