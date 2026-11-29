#include "libs/json.hpp"
#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
#include <array>
#include <unordered_set>
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <format>
#include <fstream>
using namespace std;
namespace fs = filesystem;
using json = nlohmann::ordered_json;

enum class Difficulty { Easy, Medium, Hard };

class level {
private:
	string word_;
	string scrambled_word_;
	bool solved_;
	Difficulty difficulty_;
public:
	level(string word, string scrambled_word, Difficulty difficulty) {
		word_ = word;
		scrambled_word_ = scrambled_word;
		difficulty_ = difficulty;
		solved_ = false;
	}
	bool isSolved() const {return solved_;}
	void markSolved() {solved_ = true;};
	Difficulty getDifficulty() const {return difficulty_;}
};

vector<string> unsolved_easy;
vector<string> unsolved_medium;
vector<string> unsolved_hard;

bool loadUnsolvedWords(const string &player_name , vector<string> &easy_words, 
                        vector<string> &medium_words,
                        vector<string> &hard_words) {

  const array<string, 3> DIFFICULTIES = {"easy", "medium", "hard"};
  const array<vector<string> *, 3> wordsArr = {&easy_words, &medium_words, &hard_words};
  unordered_set<string> solved;  

  ifstream save("saves/" + player_name + ".json");
  if(not save.is_open()) return false;

  json player = json::parse(save, nullptr, false);
  if(player.is_discarded() or not player.contains("wordsSolved")) return false;

  for (const string &difficulty : DIFFICULTIES) {
    for (const json &word : player["wordsSolved"].value(difficulty, json::array())) {
      solved.insert(word.get<string>());
    }
  }

  for(size_t i = 0; i < DIFFICULTIES.size(); ++i) {
    ifstream words("data/words_" + DIFFICULTIES[i] + ".txt");
    if(not words.is_open()) return false;

    string line;
    while (getline(words, line)) {
      if (not line.empty() and not solved.contains(line)) {
        wordsArr[i]->push_back(line);
      }
    }
  }

  // for_each(unsolved_easy.begin(), unsolved_easy.end(), [](string word) {
  //   cout << word << ' ';
  // });
  // cout << '\n';
  // for_each(unsolved_medium.begin(), unsolved_medium.end(), [](string word) {
  //   cout << word << ' ';
  // });
  // cout << '\n';
  // for_each(unsolved_hard.begin(), unsolved_hard.end(), [](string word) {
  //   cout << word << ' ';
  // });
  cout << '\n';
  return true;
}



void showGameMenu() {
  string menu = R"(
  === Word Scramble ===
1. Easy Level
2. Medium Level
3. Hard Level
4. High Scores
5. Rules
6. Back )";

  cout << menu;
}

bool saveExists(const string &name) {
  return fs::is_regular_file(fs::path("saves") / (name + ".json"));
}

string getValidName() {
  string name;
  while (true) {
    cout << "Enter name: ";
    cin >> name;
    if (all_of(name.begin(), name.end(), ::isalnum))
      return name;
    cout << "Letters and numbers only.\n";
  }
}

bool createSaveFile(const string &name) {
  fs::create_directories("saves");

  ofstream file("saves/" + name + ".json");
  if (!file)
    return false;

	json player = {
		{"name", name},
		{"easySolved", 0},
		{"mediumSolved", 0},
		{"hardSolved", 0},
		{"wordsSolved", {
			{"easy", json::array()},
			{"medium", json::array()},
			{"hard", json::array()} } 
		}
	};

  file << player.dump(2);
  return true;
}

void runGame() {
  string name = getValidName();
  if (not saveExists(name))
  {
    if (createSaveFile(name))
    {
      cout << "Hi " << name << '\n';
    }
  }
  else
  {
    cout << "Welcome back, " << name << '\n';
  }
  loadUnsolvedWords(name, unsolved_easy, unsolved_medium, unsolved_hard);
  showGameMenu();
}

int main() {
  runGame();
}