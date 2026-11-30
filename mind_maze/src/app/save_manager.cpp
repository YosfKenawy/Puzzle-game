#include "app/save_manager.h"

#include <filesystem>
#include <fstream>
#include <sstream>

#include "core/json_helpers.h"

using namespace std;
namespace fs = filesystem;

SaveManager::SaveManager(const string& save_dir, const GameList& games)
	: save_dir_(save_dir), games_(games) {}

string SaveManager::pathFor(const string& name) const {
	return save_dir_ + "/" + name + ".json";
}

bool SaveManager::exists(const string& name) const {
	return fs::exists(pathFor(name));
}

Player SaveManager::load(const string& name) const {
	Player player(name);
	if (!exists(name)) return player;

	ifstream file(pathFor(name));
	stringstream buffer;
	buffer << file.rdbuf();
	const Json text = buffer.str();

	const Json games_json = jsonGetObject(text, "games");
	for (const auto& game : games_) {
		const Json game_json = jsonGetObject(games_json, game->key());
		for (Difficulty difficulty : allDifficulties) {
			const Json slot_json = jsonGetObject(game_json, difficultyKey(difficulty));
			if (!slot_json.empty()) {
				player.setSlot(game->key(), difficulty,
					game->loadLevel(slot_json, difficulty));
			}
		}
	}
	return player;
}

void SaveManager::save(const Player& player) const {
	string text = "{\n  \"name\": \"" + player.name() + "\",\n";
	text += "  \"games\": {\n";
	for (size_t g = 0; g < games_.size(); ++g) {
		const string& key = games_[g]->key();
		text += "    \"" + key + "\": {\n";
		for (size_t d = 0; d < 3; ++d) {
			Difficulty difficulty = allDifficulties[d];
			const Level* level = player.slot(key, difficulty);
			text += "      \"" + difficultyKey(difficulty) + "\": ";
			text += (level == nullptr) ? "null" : level->toJson();
			text += (d < 2) ? ",\n" : "\n";
		}
		text += (g + 1 < games_.size()) ? "    },\n" : "    }\n";
	}
	text += "  }\n}\n";

	fs::create_directories(save_dir_);
	const string path = pathFor(player.name());
	{
		ofstream file(path + ".tmp");
		file << text;
	}
	fs::rename(path + ".tmp", path);
}
