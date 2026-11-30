# Puzzle Game

A C++ console puzzle project containing the Mind Maze application and two
standalone puzzle programs.

## Repository layout

```
mind_maze/                 Mind Maze app (menus, saves, high scores, games)
word-scramble-game/        Standalone Word Scramble game (source of the word lists)
standalone/sudoku/         Standalone Sudoku prototype
docs/                      Design document and class diagram
```

## Build and run

From the repository root:

```bash
make mind_maze
cd mind_maze && ./mind_maze_app
```

```bash
make word_scramble
cd word-scramble-game && ./game
```

```bash
make sudoku
cd standalone/sudoku && ./sudoku
```

Run each program from its own folder because they read `data/`, `saves/` and
`highscores.json` relative to the working directory.

You can also build one project directly:

```bash
cd mind_maze
g++ -std=c++17 -Wall -Wextra -Isrc src/main.cpp src/core/*.cpp src/app/*.cpp src/games/*/*.cpp -o mind_maze_app
```

## Current status

- `mind_maze` has the complete menu, player save/resume, timer and high-score
  system.
- Word Scramble in `mind_maze` uses the word lists and scramble behaviour from
  `word-scramble-game`.
- Wordle, Sudoku, Memory Cards and Crosswords in `mind_maze` are still stubs.
- The standalone Word Scramble and Sudoku programs are kept as reference
  implementations while their logic is moved into the app.

## Documentation

- `docs/mind-maze-overview-design.md` - intended game design
- `docs/class-diagram/` - UML class diagram
- `word-scramble-game/docs/` - standalone Word Scramble documentation
