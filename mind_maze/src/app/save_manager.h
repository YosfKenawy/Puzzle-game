#pragma once

#include <string>

#include "core/game.h"
#include "core/player.h"

using namespace std;

class SaveManager {
public:
	SaveManager(const string& save_dir, const GameList& games);

	bool exists(const string& name) const;
	Player load(const string& name) const;
	void save(const Player& player) const;

private:
	string pathFor(const string& name) const;

	string save_dir_;
	const GameList& games_;
};
