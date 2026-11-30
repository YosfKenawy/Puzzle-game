# Word Scramble

A simple console game in C++. A word is shuffled and you type the original word.

## Requirements

- C++20 compiler (g++, clang++, MSVC)
- [nlohmann/json](https://github.com/nlohmann/json) (included in `libs/json.hpp`)

## Build and run

Run from the project folder, because `data/` and `saves/` are read by relative path.

```
g++ -std=c++20 game.cpp -o game
./game
```

## How to play

1. Enter your name (letters and digits only). A new name creates a new player, an existing name loads that player's progress.
2. Pick a difficulty from the menu.
3. Unscramble the letters and type the word.

```
  === Word Scramble ===
1. Easy Level
2. Medium Level
3. Hard Level
4. High Scores
5. Rules
6. Quit
```

### In-game keys

Keys are uppercase.

| Input | Action |
| ----- | ------ |
| the word | check your answer |
| `N` | new Level (new word, same difficulty) |
| `B` | back to the menu |
| `H` | hint (not working yet) |
| `R` | rules (not working yet) |

A wrong guess shows `Wrong, try again` and you can guess again. A solved word is saved and is never offered again.

## Project structure

```
game.cpp          game code
libs/json.hpp     JSON library
data/             word lists, one word per line
  words_easy.txt
  words_medium.txt
  words_hard.txt
saves/            player files, created when you play
```

## Adding words

Add one word per line to a file in `data/`. New words appear the next time the game starts, including for existing players.

## Save file

`saves/<name>.json`:

```json
{
  "name": "zeyad",
  "easySolved": 0,
  "mediumSolved": 0,
  "hardSolved": 0,
  "wordsSolved": { "easy": [], "medium": [], "hard": [] }
}
```

## Not finished yet

- High Scores, Rules, Hint (`H`) and Rules (`R`) do nothing yet.
- The game ends after a correct answer or after Quit.
- If you solve every word of a difficulty, starting that difficulty will crash.
