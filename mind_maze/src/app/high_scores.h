#pragma once

#include <map>
#include <string>
#include <vector>

#include "core/game.h"
#include "core/score_entry.h"
#include "core/types.h"

using namespace std;

class HighScores {
public:
	HighScores(const string& file_path, const GameList& games);

	void load();
	void save() const;

	void recordSolve(const string& game_key, Difficulty difficulty,
		const string& name, int seconds);

	vector<ScoreEntry> top10(const string& game_key,
		Difficulty difficulty) const;
	vector<ScoreEntry> overall(const string& game_key) const;

	const ScoreEntry* find(const string& game_key, Difficulty difficulty,
		const string& name) const;

	void show(const Game& game, Difficulty difficulty) const;
	void showOverall(const Game& game) const;

	static string formatAverage(const ScoreEntry& entry);

private:
	static string listKey(const string& game_key, Difficulty difficulty);
	void printTable(const string& title,
		const vector<ScoreEntry>& list) const;

	string file_path_;
	vector<string> game_keys_;
	map<string, vector<ScoreEntry>> entries_;
};
