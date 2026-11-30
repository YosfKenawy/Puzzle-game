#include "core/input_validator.h"

#include <cctype>
#include <cstdlib>
#include <iostream>

using namespace std;

namespace {

string trim(const string& text) {
	size_t first = 0;
	while (first < text.size() &&
		isspace(static_cast<unsigned char>(text[first]))) {
		++first;
	}
	size_t last = text.size();
	while (last > first &&
		isspace(static_cast<unsigned char>(text[last - 1]))) {
		--last;
	}
	return text.substr(first, last - first);
}

string readLine() {
	string line;
	if (!getline(cin, line)) exit(0);
	return trim(line);
}

}

bool InputValidator::isValidName(const string& name) {
	if (name.empty() || name.size() > 15) return false;
	for (char c : name) {
		if (!isalnum(static_cast<unsigned char>(c))) return false;
	}
	return true;
}

string InputValidator::readName() {
	while (true) {
		cout << "Enter your name: ";
		string name = readLine();
		for (char& c : name) {
			c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
		}
		if (isValidName(name)) return name;
		cout << "Invalid name. Use 1 to 15 letters or digits.\n";
	}
}

int InputValidator::readMenuChoice(int min, int max) {
	while (true) {
		cout << "Choose (" << min << "-" << max << "): ";
		string line = readLine();
		bool all_digits = !line.empty() && line.size() <= 6;
		for (char c : line) {
			if (!isdigit(static_cast<unsigned char>(c))) all_digits = false;
		}
		if (all_digits) {
			int choice = atoi(line.c_str());
			if (choice >= min && choice <= max) return choice;
		}
		cout << "Invalid choice, try again.\n";
	}
}

char InputValidator::readCommand() {
	while (true) {
		cout << "> ";
		string line = readLine();
		if (!line.empty()) {
			return static_cast<char>(
				toupper(static_cast<unsigned char>(line[0])));
		}
		cout << "Invalid input, try again.\n";
	}
}

InputResult InputValidator::readLevelInput(string* text) {
	cout << "> ";
	string line = readLine();
	if (line.empty()) return InputResult::Invalid;
	if (line.size() == 1) {
		switch (toupper(static_cast<unsigned char>(line[0]))) {
			case 'R':
				return InputResult::Reset;
			case 'H':
				return InputResult::Hint;
			case 'I':
				return InputResult::Rules;
			case 'S':
				return InputResult::SaveQuit;
			default:
				break;
		}
	}
	*text = line;
	return InputResult::Text;
}
