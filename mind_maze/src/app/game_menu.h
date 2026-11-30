#pragma once

#include "app/high_scores.h"
#include "core/game.h"
#include "core/player.h"

using namespace std;

class GameMenu {
public:
	GameMenu(Game& game, HighScores& high_scores);

	void show(Player& player);

private:
	void playDifficulty(Player& player, Difficulty difficulty);
	void showHighScores() const;
	int askContinueOrNew() const;
	Difficulty askDifficulty() const;

	Game& game_;
	HighScores& high_scores_;
};
