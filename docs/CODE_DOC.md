# Mind Maze: Word Scramble, Code Documentation

What the code in this repository does **today**. The planned final design is in [README.md](README.md).

## Requirements

- C++20 compiler (uses `std::unordered_set::contains`)
- [nlohmann/json](https://github.com/nlohmann/json), already included as `libs/json.hpp`

## Build and run

Run from the project root, because the `data/` and `saves/` paths are relative:

```
g++ -std=c++20 game.cpp -o game
./game
```

## Project structure

```
game.cpp          all game code
libs/json.hpp     nlohmann JSON library
data/             word lists, one word per line
  words_easy.txt
  words_medium.txt
  words_hard.txt
saves/            created at runtime, one JSON file per player (git-ignored)
.clang-format
.gitignore
```

## How it works

1. `main()` calls `runGame()`.
2. `runGame()` asks for a name (`getValidName`, letters and digits only). If `saves/<name>.json` does not exist it is created, otherwise the player is welcomed back.
3. `loadUnsolvedWords()` reads the three word files and keeps only the words the player has not solved yet.
4. `showGameMenu()` shows the menu. Options 1 to 3 pick a random unsolved word, scramble it and start a Level.
5. `showLevel()` prints the Level, then `getGuess()` reads the input.

### In-game controls

Keys are case-sensitive (uppercase only):

| Input | Action |
| ----- | ------ |
| the word | correct: prints `Correct!`, saves the word as solved |
| `N` | new Level with the same difficulty (new word) |
| `B` | back to the game menu |
| `H` | hint: not implemented yet (does nothing) |
| `R` | rules: not implemented yet (does nothing) |
| anything else | `Wrong, try again`, same Level is shown again |

Answers are case-sensitive, and wrong guesses are unlimited. After a correct answer the program ends.

### Game menu

| Option | What happens |
| ------ | ------------ |
| 1 / 2 / 3 | start an Easy / Medium / Hard Level |
| 4 High Scores | not implemented yet |
| 5 Rules | not implemented yet |
| 6 Quit | not implemented yet (the program just ends) |

## Data files

Plain text, one lowercase word per line. Empty lines are ignored. Add words to a file and they are picked up on the next start, including for existing players.

## Save file

`saves/<name>.json`, created when a new name is entered:

```json
{
  "name": "zeyad",
  "easySolved": 0,
  "mediumSolved": 0,
  "hardSolved": 0,
  "wordsSolved": {
    "easy": [],
    "medium": [],
    "hard": []
  }
}
```

- `*Solved`: number of solved Levels per difficulty.
- `wordsSolved`: the solved words per difficulty. These words are never offered again.
- Saved only when a Level is solved. There is no in-progress Level, timer or high score data yet.

## Code reference

### Globals

| Name | Purpose |
| ---- | ------- |
| `playerName` | name of the current player |
| `unsolved_easy`, `unsolved_medium`, `unsolved_hard` | words the player has not solved yet |

### `enum class Difficulty`

`Easy`, `Medium`, `Hard`.

### `class Level`

One Word Scramble Level.

| Member | Purpose |
| ------ | ------- |
| `Level(word, scrambled_word, difficulty)` | creates a Level, `solved_` starts `false` |
| `isSolved()`, `getDifficulty()`, `getscrambled_word()`, `getWord()` | getters |
| `static scramble_word(word)` | shuffles the letters with `mt19937` until the result differs from the word |
| `guessWord(guess)` | `true` if the guess equals the word (not used yet, `getGuess` compares directly) |

### Functions

| Function | Purpose |
| -------- | ------- |
| `difficultyToString(d)` | `Difficulty` to `"Easy"` / `"Medium"` / `"Hard"` |
| `saveWordToJson(level)` | adds the solved word to `wordsSolved` and increments the matching `*Solved` counter |
| `randomWord(words)` | random word from a vector |
| `createLevel(d)` | picks a random unsolved word for `d`, scrambles it, returns a `Level` |
| `loadUnsolvedWords(name, easy, medium, hard)` | reads the save file and word files, fills the three vectors with unsolved words |
| `getValidChoice(min, max)` | reads an int in range, re-asks on invalid input |
| `showLevel(level)` | prints the Level screen, then calls `getGuess` |
| `getGuess(level)` | reads and handles the player's input |
| `showGameMenu()` | prints the game menu and handles the choice |
| `saveExists(name)` | checks if `saves/<name>.json` exists |
| `getValidName()` | asks for a name until it contains only letters and digits |
| `createSaveFile(name)` | creates `saves/` and a new save file |
| `runGame(name)` | startup flow (name, save file, load words, menu) |

## Known limitations

- The Level screen shows a placeholder for hints (`still / still`).
- If a player solved every word of a difficulty (or the save file is unreadable) the word list is empty and starting a Level is undefined behavior (`// TODO` in `createLevel`).
- Names are not lowercased and have no length limit, so `Zeyad` and `zeyad` are different players.
- `showLevel`, `getGuess` and `showGameMenu` call each other recursively instead of looping.
- Many commented-out debug blocks and `TODO`s are still in `game.cpp`.

For everything planned but not written, see section 11 of [README.md](README.md).
