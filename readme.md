# CLI Game Arcade

A collection of classic two-player games played entirely in the terminal, written in C11.

## Features

- Completely command-line based
- Text-based input only (no external GUI or libraries required)
- Local two-player multiplayer for all games

## Included Games

- Tic-Tac-Toe
- Mastermind
- Mancala
- Connect 4
- Othello
- Checkers
- Battleship
- Chess

## Tech Stack

- **Language:** C (C11 standard)

## Prerequisites

- A C11-compatible compiler (e.g., `gcc` / MinGW on Windows, `gcc` or `clang` on Linux/macOS)
- Git (optional, if cloning the repository)

## Installation & Build

1. Clone the repository:
   ```bash
   git clone [https://github.com/](https://github.com/)<username>/CLI-Game-Arcade.git
   cd CLI-Game-Arcade
   ```

2. Compile the project from the root directory:
   ```bash
   gcc -std=c11 -Wall -Wextra -Iinclude \
     src/main.c src/utils.c src/tictactoe.c src/mastermind.c \
     src/mancala.c src/connect4.c src/othello.c src/checkers.c \
     src/battleship.c src/chess.c -o arcade
   ```

## Usage

Run the compiled executable from the root directory:

- **Linux / macOS:**
  ```bash
  ./arcade
  ```
- **Windows (MinGW):**
  ```bash
  arcade.exe
  ```

Follow the on-screen menu to select a game and enter moves via text input.

![CLI Game Arcade Main Menu](main_page.jpeg)

## Project Structure

```text
CLI-Game-Arcade/
├── include/
│   ├── battleship.h
│   ├── checkers.h
│   ├── chess.h
│   ├── connect4.h
│   ├── mancala.h
│   ├── mastermind.h
│   ├── othello.h
│   ├── tictactoe.h
│   └── utils.h
├── src/
│   ├── battleship.c
│   ├── checkers.c
│   ├── chess.c
│   ├── connect4.c
│   ├── main.c
│   ├── mancala.c
│   ├── mastermind.c
│   ├── othello.c
│   ├── tictactoe.c
│   └── utils.c
├── main_page.jpeg
└── README.md
```

## Contributing

1. Fork the repository.
2. Create a new branch (`git checkout -b feature/your-feature`).
3. Commit your changes (`git commit -m "Add your feature"`).
4. Push to the branch (`git push origin feature/your-feature`).
5. Open a Pull Request.

## License

This project is licensed under the [MIT](LICENSE) License.