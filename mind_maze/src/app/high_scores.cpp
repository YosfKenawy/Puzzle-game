#include "app/high_scores.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

#include "core/json_helpers.h"
#include "core/timer.h"

using namespace std;
namespace fs = filesystem;

namespace {

string toUpper(string text) {
	for (char& c : text) {
		c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
	}
	return text;
}

bool isBetter(const ScoreEntry& a, const ScoreEntry& b) {
	if (a.solved() != b.solved()) return a.solved() > b.solved();
	return a.total_seconds() < b.total_seconds();
}

vector<ScoreEntry> sortedTop10(vector<ScoreEntry> list) {
	stable_sort(list.begin(), list.end(), isBetter);
	if (list.size() > 10) list.erase(list.begin() + 10, list.end());
	return list;
}

}

HighScores::HighScores(const string& file_path, const GameList& games)
	: file_path_(file_path) {
	for (const auto& game : games) {
		game_keys_.push_back(game->key());
		for (Difficulty difficulty : allDifficulties) {
			entries_[listKey(game->key(), difficulty)];
		}
	}
}

string HighScores::listKey(const string& game_key,
	Difficulty difficulty) {
	return game_key + "/" + difficultyKey(difficulty);
}

void HighScores::load() {
	ifstream file(file_path_);
	if (!file) return;
	stringstream buffer;
	buffer << file.rdbuf();
	const Json text = buffer.str();

	for (const string& key : game_keys_) {
		const Json game_json = jsonGetObject(text, key);
		for (Difficulty difficulty : allDifficulties) {
			const Json array = jsonGetObject(game_json, difficultyKey(difficulty));
			vector<ScoreEntry>& list = entries_[listKey(key, difficulty)];
			list.clear();
			size_t pos = 0;
			while (true) {
				size_t open = array.find('{', pos);
				if (open == string::npos) break;
				size_t close = array.find('}', open);
				if (close == string::npos) break;
				const Json element = array.substr(open, close - open + 1);
				list.push_back(ScoreEntry(jsonGetString(element, "name"),
					jsonGetInt(element, "solved"),
					jsonGetInt(element, "totalSeconds")));
				pos = close + 1;
			}
		}
	}
}

void HighScores::save() const {
	string text = "{\n";
	for (size_t g = 0; g < game_keys_.size(); ++g) {
		text += "  \"" + game_keys_[g] + "\": {\n";
		for (size_t d = 0; d < 3; ++d) {
			Difficulty difficulty = allDifficulties[d];
			const auto& list = entries_.at(listKey(game_keys_[g], difficulty));
			text += "    \"" + difficultyKey(difficulty) + "\": [";
			for (size_t i = 0; i < list.size(); ++i) {
				if (i > 0) text += ", ";
				text += "{ \"name\": \"" + list[i].name() +
					"\", \"solved\": " + to_string(list[i].solved()) +
					", \"totalSeconds\": " + to_string(list[i].total_seconds()) +
					" }";
			}
			text += (d < 2) ? "],\n" : "]\n";
		}
		text += (g + 1 < game_keys_.size()) ? "  },\n" : "  }\n";
	}
	text += "}\n";

	const string temp_path = file_path_ + ".tmp";
	{
		ofstream file(temp_path);
		file << text;
	}
	fs::rename(temp_path, file_path_);
}

void HighScores::recordSolve(const string& game_key, Difficulty difficulty,
	const string& name, int seconds) {
	vector<ScoreEntry>& list = entries_[listKey(game_key, difficulty)];
	for (ScoreEntry& entry : list) {
		if (entry.name() == name) {
			entry.addSolve(seconds);
			save();
			return;
		}
	}
	ScoreEntry entry(name, 0, 0);
	entry.addSolve(seconds);
	list.push_back(entry);
	save();
}

vector<ScoreEntry> HighScores::top10(const string& game_key,
	Difficulty difficulty) const {
	return sortedTop10(entries_.at(listKey(game_key, difficulty)));
}

vector<ScoreEntry> HighScores::overall(const string& game_key) const {
	vector<ScoreEntry> merged;
	for (Difficulty difficulty : allDifficulties) {
		for (const ScoreEntry& entry : entries_.at(listKey(game_key, difficulty))) {
			bool found = false;
			for (ScoreEntry& total : merged) {
				if (total.name() == entry.name()) {
					total = ScoreEntry(total.name(), total.solved() + entry.solved(),
						total.total_seconds() + entry.total_seconds());
					found = true;
					break;
				}
			}
			if (!found) merged.push_back(entry);
		}
	}
	return sortedTop10(merged);
}

const ScoreEntry* HighScores::find(const string& game_key,
	Difficulty difficulty,
	const string& name) const {
	for (const ScoreEntry& entry : entries_.at(listKey(game_key, difficulty))) {
		if (entry.name() == name) return &entry;
	}
	return nullptr;
}

string HighScores::formatAverage(const ScoreEntry& entry) {
	Timer timer;
	timer.setSeconds(static_cast<int>(entry.averageSeconds() + 0.5));
	return timer.format();
}

void HighScores::show(const Game& game, Difficulty difficulty) const {
	printTable(toUpper(game.name()) + " - " + toUpper(difficultyName(difficulty)) +
		" - HIGH SCORES",
		top10(game.key(), difficulty));
}

void HighScores::showOverall(const Game& game) const {
	printTable(toUpper(game.name()) + " - OVERALL - HIGH SCORES",
		overall(game.key()));
}

void HighScores::printTable(const string& title,
	const vector<ScoreEntry>& list) const {
	cout << "\n=== " << title << " ===\n";
	if (list.empty()) {
		cout << "No scores yet.\n";
		return;
	}
	cout << left << setw(4) << "#" << setw(12) << "Name"
		<< setw(8) << "Solved" << "Avg time\n";
	for (size_t i = 0; i < list.size(); ++i) {
		cout << left << setw(4) << (to_string(i + 1) + ".")
			<< setw(12) << list[i].name() << setw(8)
			<< list[i].solved() << formatAverage(list[i]) << "\n";
	}
}
