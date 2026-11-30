#pragma once

#include <string>

#include "core/types.h"

using namespace std;

class InputValidator {
public:
	InputValidator() = delete;

	static bool isValidName(const string& name);

	static string readName();

	static int readMenuChoice(int min, int max);

	static char readCommand();

	static InputResult readLevelInput(string* text);
};
