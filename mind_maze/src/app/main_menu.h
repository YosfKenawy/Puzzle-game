#pragma once

#include <string>

#include "core/game.h"
#include "core/player.h"

using namespace std;

class MainMenu {
public:
	explicit MainMenu(const GameList& games);

	int show(const Player& player) const;

private:
	string statusOf(const Game& game, const Player& player) const;

	const GameList& games_;
};
