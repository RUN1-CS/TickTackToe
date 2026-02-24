# Tic Tac Toe - All OS (Except windows)

A classic Tic Tac Toe game implementation for all operating systems using ncurses library.

## Features

- Cross-platform compatibility (Linux, macOS)
- Interactive terminal-based UI using ncurses
- Human vs Computer gameplay
- Simple and intuitive controls

## Prerequisites

- C/C++ compiler (g++)
- ncurses library

## Installation

### Linux (Ubuntu/Debian)

```bash
sudo apt-get install libncurses5-dev libncursesw5-dev
```

### Linux (Fedora/RHEL)

```bash
sudo dnf install ncurses-devel
```

### macOS

```bash
brew install ncurses
```

## Building

```bash
g++ main.cpp -o TickTackToe -lncurses -pthread
```

Or if using ncurses from Homebrew on macOS:

```bash
g++ -o tictactoe tictactoe.cpp -I/usr/local/opt/ncurses/include -L/usr/local/opt/ncurses/lib -lncurses
```

## Running

```bash
./tictactoe
```

Then follow the on-screen instructions to play the game.

## Gameplay

- Use arrows to navigate
- Player is X, Computer is O
- First player to get three in a row wins!

## License

GNU GPL v3.0

## Easter Egg

Don't run this on windows.
