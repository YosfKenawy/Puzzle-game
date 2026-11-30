#pragma once

#include <functional>
#include <map>
#include <string>

#include "core/level.h"
#include "core/types.h"

using namespace std;

class Player {
public:
	Player();
	explicit Player(const string& name);

	const string& name() const;

	Level* slot(const string& game_key, Difficulty difficulty) const;
	void setSlot(const string& game_key, Difficulty difficulty,
		LevelPtr level);
	void clearSlot(const string& game_key, Difficulty difficulty);
	bool hasSavedLevel(const string& game_key) const;

	void autoSave() const;
	void setAutoSave(function<void()> auto_save);

private:
	string name_;
	map<string, LevelPtr> slots_;
	function<void()> auto_save_;
};
