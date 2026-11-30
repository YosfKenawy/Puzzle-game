#include "core/player.h"

#include <utility>

using namespace std;

namespace {

string slotKey(const string& game_key, Difficulty difficulty) {
	return game_key + "/" + difficultyKey(difficulty);
}

}

Player::Player() {}

Player::Player(const string& name) : name_(name) {}

const string& Player::name() const { return name_; }

Level* Player::slot(const string& game_key, Difficulty difficulty) const {
	auto it = slots_.find(slotKey(game_key, difficulty));
	if (it == slots_.end()) return nullptr;
	return it->second.get();
}

void Player::setSlot(const string& game_key, Difficulty difficulty,
	LevelPtr level) {
	slots_[slotKey(game_key, difficulty)] = move(level);
}

void Player::clearSlot(const string& game_key, Difficulty difficulty) {
	slots_.erase(slotKey(game_key, difficulty));
}

bool Player::hasSavedLevel(const string& game_key) const {
	for (Difficulty difficulty : allDifficulties) {
		if (slot(game_key, difficulty) != nullptr) return true;
	}
	return false;
}

void Player::autoSave() const {
	if (auto_save_) auto_save_();
}

void Player::setAutoSave(function<void()> auto_save) {
	auto_save_ = move(auto_save);
}
