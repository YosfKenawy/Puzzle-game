#pragma once

#include <string>

#include "core/game.h"

using namespace std;

class WordScramble : public Game {
public:
	WordScramble();

	int attempts() const override;
	string howToPlay() const override;
	LevelPtr createLevel(Difficulty difficulty) const override;
	LevelPtr loadLevel(const Json& json, Difficulty difficulty) const override;
	PlayResult play(Difficulty difficulty, Player& player) override;
};
