#pragma once

#include <memory>
#include <string>
#include <vector>

#include "core/level.h"
#include "core/types.h"

using namespace std;

class Player;

class Game {
public:
	virtual ~Game() = default;

	const string& key() const { return key_; }
	const string& name() const { return name_; }

	virtual int attempts() const = 0;
	virtual string howToPlay() const = 0;
	virtual LevelPtr createLevel(Difficulty difficulty) const = 0;
	virtual LevelPtr loadLevel(const Json& json, Difficulty difficulty) const = 0;

	virtual PlayResult play(Difficulty difficulty, Player& player) = 0;

	void showRules() const;
	int playAgainMenu() const;

protected:
	Game(const string& key, const string& name);

	string key_;
	string name_;
};

using GameList = vector<unique_ptr<Game>>;
