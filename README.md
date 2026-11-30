# Mind Maze

A C++17 console puzzle app with a shared menu, player saves, timers and high
scores. All games live inside `mind_maze/`.

## Layout

```
mind_maze/
  src/core/              Game, Level, Player, Timer, JSON helpers
  src/app/               App, menus, SaveManager, HighScores
  src/games/word_scramble/
  src/games/sudoku/
  src/games/wordle/      (stub)
  src/games/memory_cards/(stub)
  src/games/crosswords/  (stub)
  data/                  Word Scramble word lists
docs/                    Design document and class diagram
```

## Build and run

From the repository root:

```bash
make mind_maze
cd mind_maze
./mind_maze_app
```

Or build directly:

```bash
cd mind_maze
g++ -std=c++17 -Wall -Wextra -Isrc src/main.cpp src/core/*.cpp src/app/*.cpp src/games/*/*.cpp -o mind_maze_app
```

Run from inside `mind_maze/` because the app reads `data/`, `saves/` and
`highscores.json` relative to the working directory.

## Games

- **Word Scramble** - playable. Loads `data/words_easy.txt`,
  `data/words_medium.txt` and `data/words_hard.txt`.
- **Sudoku** - playable. Generated puzzles, hints, save/resume and high scores.
- **Wordle, Memory Cards, Crosswords** - folders exist, but they are still
  stubs.

## Controls inside a level

- `R` - reset
- `H` - hint
- `I` - rules
- `S` - save and quit

Sudoku also accepts `row col value` (for example `4 2 7`) and `0` clears a
cell.

## Data

- `saves/<name>.json` - per-player saved levels (git-ignored)
- `highscores.json` - shared high scores (git-ignored)

## Documentation

- `docs/mind-maze-overview-design.md`
- `docs/class-diagram/`
