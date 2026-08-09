# Chess

A simple 2D chess GUI written in C++ with [SFML](https://www.sfml-dev.org/), playable against the [Stockfish](https://stockfishchess.org/) engine.

Drag and drop pieces on the board to move them; press **Space** to let Stockfish play the next move; press **Backspace** to undo the last move.

## How it works

- `main.cpp` — renders the board and pieces with SFML, handles mouse/keyboard input, and keeps track of the move list in [UCI](https://en.wikipedia.org/wiki/Universal_Chess_Interface) notation (e.g. `e2e4`).
- `Connector.hpp` — spawns the Stockfish engine as a subprocess and talks to it over pipes using the UCI protocol, sending the current move list and reading back the engine's `bestmove`.
- `images/` — board and piece sprites.

## Build & run (macOS)

Requires [SFML](https://www.sfml-dev.org/) and [Stockfish](https://stockfishchess.org/), both installable via Homebrew:

```bash
brew install sfml stockfish
```

Then, from the `14 Chess` folder:

```bash
clang++ -std=c++17 main.cpp -o chess \
  -I/opt/homebrew/opt/sfml/include -L/opt/homebrew/opt/sfml/lib \
  -lsfml-graphics -lsfml-window -lsfml-system
./chess
```

## Notes

This project originally targeted Windows (it shelled out to a bundled `stockfish.exe` using the Windows API). It has since been ported to use POSIX pipes/`fork`/`exec` and SFML 3, so it now also builds and runs natively on macOS/Linux (with SFML and Stockfish installed via your package manager).
