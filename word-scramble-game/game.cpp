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
#include <random>
using namespace std;
namespace fs = filesystem;
using json = nlohmann::ordered_json;

enum class Difficulty { Easy, Medium, Hard };

string playerName;
vector<string> unsolved_easy;
vector<string> unsolved_medium;
vector<string> unsolved_hard;


class Level {
private:
	string word_;
	string scrambled_word_;
	bool solved_;
	Difficulty difficulty_;
public:
	Level(string word, string scrambled_word, Difficulty difficulty) {
		word_ = word;
		scrambled_word_ = scrambled_word;
		difficulty_ = difficulty;
		solved_ = false;
	}

	bool isSolved() const {return solved_;}
	// void markSolved() {solved_ = true;};
	Difficulty getDifficulty() const {return difficulty_;}
	string getscrambled_word() const {return scrambled_word_;}
	string getWord() const {return word_;}
  
  static string scramble_word(const string& word) {
    string s = word;
    static mt19937 rng(random_device{}());
    do
    {
      shuffle(s.begin(), s.end(), rng);
    } while (s == word);

    return s;
  }

  bool guessWord(string guess) {
    return guess == getWord();
  }

};


void getGuess(Level level);
void showLevel (Level level);
void showGameMenu();


string difficultyToString(Difficulty d) {
  switch (d) {
  case Difficulty::Easy:
    return "Easy";
  case Difficulty::Medium:
    return "Medium";
  case Difficulty::Hard:
    return "Hard";
  }
  return "Unknown";
}


bool saveWordToJson(Level level) {
  const string path = "saves/" + playerName + ".json";

  ifstream save(path);
  if(not save.is_open()) return false;

  json player = json::parse(save, nullptr, false);
  if(player.is_discarded() or not player.contains("wordsSolved")) return false;

  string d = difficultyToString(level.getDifficulty());


  d = char(tolower(d.front())) + d.substr(1);
  
  // transform(d.begin(), d.end(), d.begin(), [](char c) {
  //   return tolower(c);
  // });

  player["wordsSolved"][d].push_back(level.getWord());
  player[d + "Solved"] = player[d + "Solved"].get<int>() + 1;\

  ofstream out(path);
  if(not out.is_open()) return false;
  out << player.dump(2);
  return true;
}


string randomWord(const vector<string>& words) {
  static mt19937 rng(random_device{}());
  uniform_int_distribution<size_t> dist(0, words.size() - 1);
  return words[dist(rng)];
}

// TODO: handle if unsolved arr is empty
Level createLevel(Difficulty d) {
  // choose random word from vectors unsolved based on d
  string word;
  if(d == Difficulty::Easy) {
    word = randomWord(unsolved_easy);
  } else if(d == Difficulty::Medium) {
    word = randomWord(unsolved_medium);
  } else if(d == Difficulty::Hard) {
    word = randomWord(unsolved_hard);
  } 
  // scramble it and create a level
  string scrambled_word = Level::scramble_word(word); 
  return Level(word, scrambled_word, d);
}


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

int getValidChoice(int min = 1, int max = 6) {
  int choice;
  while (true) {
    cout << "\nChoose (" << min << "-" << max << "): ";
    if (cin >> choice && choice >= min && choice <= max) {
      return choice;
    }
    cin.clear(); // reset error state
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard bad input
    cout << "Invalid input, try again.\n";
  }
}



void showLevel (Level level) {
  string scrambled = level.getscrambled_word();

  cout << "\n\n -------- Level --------\n\n";

  cout << "Difficulty - " << difficultyToString(level.getDifficulty()) << "\n\n";
  
  cout << "Hints left: " << "still / still" << "\n\n";
  
  
  cout << "Scrambled : "; 
  
  for_each(scrambled.begin(), scrambled.end(), [](char c) {
    cout << c << ' '; } 
  );

  cout << "\n\n";
  
  cout << "N = New Level" << '\t' << "H = Hint" << '\t' << "R = Rules" << '\t' << "B = Back\n";
  
  cout << "\nYour guess: " ; 

  getGuess(level);
}


void showGameMenu() {
  string menu = R"(
  === Word Scramble ===
1. Easy Level
2. Medium Level
3. Hard Level
4. High Scores
5. Rules
6. Quit )";

  cout << menu;

  int choice = getValidChoice();
  switch (choice) {
  case 1:
    showLevel(createLevel(Difficulty::Easy));
    break;
  case 2:
    showLevel(createLevel(Difficulty::Medium));
    break;
  case 3:
    showLevel(createLevel(Difficulty::Hard));
    break;
  case 4:
    // highscores
    break;
  case 5:
    // Rules
    break;
  case 6:
    // Quit
    break;
  }
}

void getGuess(Level level) {
  string guess;
  // TODO: enhance thise and make it one wrong msg print
  if (not(cin >> guess)) {
    // TODO: delay after wrong msg 
    cout << "Wrong, try again\n";
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    showLevel(level);
  } else if (guess == "N") {
    showLevel(createLevel(level.getDifficulty()));
  } else if (guess == "H") {
    // TODO:
    return;
  } else if (guess == "R") {
    // TODO:
    return;
  } else if (guess == "B") {
    showGameMenu();
  } else if (guess == level.getWord()) {
    cout << "Correct!\n";
    // level.markSolved();
    saveWordToJson(level);
    // TODO: still
    // cout << "New Level ? \n";
    // cout << "Y: yes \t N: no \t B: back";
    return;
  } else {
    // TODO: delay after wrong msg 
    cout << "Wrong, try again\n";
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    showLevel(level);
  }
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

void runGame(string name = "") {
  if(name == "") name = getValidName();
  playerName = name;
  // string name = getValidName();
  if (not saveExists(name))
  {
    if (createSaveFile(name))
    {
      cout << "Hi " << name << '\n';
    }
  }
  else
  {
    cout << "\nWelcome back, " << name;
  }
  loadUnsolvedWords(name, unsolved_easy, unsolved_medium, unsolved_hard);
  showGameMenu();
}

int main(int argc, char* argv[]) {
  runGame();
  // runGame(argv[1]);
}