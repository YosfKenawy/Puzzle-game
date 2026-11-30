#include "core/json_helpers.h"

#include <cctype>
#include <cstdlib>

using namespace std;

namespace {

void skipSpaces(const Json& json, size_t* pos) {
	while (*pos < json.size() &&
		isspace(static_cast<unsigned char>(json[*pos]))) {
		++(*pos);
	}
}

size_t findValueStart(const Json& json, const string& key) {
	const string pattern = "\"" + key + "\"";
	size_t search_from = 0;
	while (true) {
		size_t pos = json.find(pattern, search_from);
		if (pos == string::npos) return string::npos;
		size_t after = pos + pattern.size();
		skipSpaces(json, &after);
		if (after < json.size() && json[after] == ':') {
			++after;
			skipSpaces(json, &after);
			return after;
		}
		search_from = pos + 1;
	}
}

}

string jsonGetString(const Json& json, const string& key) {
	size_t pos = findValueStart(json, key);
	if (pos == string::npos || pos >= json.size() || json[pos] != '"') {
		return "";
	}
	size_t end = json.find('"', pos + 1);
	if (end == string::npos) return "";
	return json.substr(pos + 1, end - pos - 1);
}

int jsonGetInt(const Json& json, const string& key) {
	size_t pos = findValueStart(json, key);
	if (pos == string::npos) return 0;
	return atoi(json.c_str() + pos);
}

Json jsonGetObject(const Json& json, const string& key) {
	size_t pos = findValueStart(json, key);
	if (pos == string::npos || pos >= json.size()) return "";
	if (json[pos] != '{' && json[pos] != '[') return "";

	int depth = 0;
	bool in_string = false;
	for (size_t i = pos; i < json.size(); ++i) {
		char c = json[i];
		if (c == '"') in_string = !in_string;
		if (in_string) continue;
		if (c == '{' || c == '[') ++depth;
		if (c == '}' || c == ']') {
			--depth;
			if (depth == 0) return json.substr(pos, i - pos + 1);
		}
	}
	return "";
}
