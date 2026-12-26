# Chess OOP – C++

A console-based chess game developed in C++ for two players. The project implements the core mechanics of chess, including piece movement validation, capturing, castling, pawn promotion, check, checkmate and stalemate detection.

The main goal of the project was to practice Object-Oriented Programming (OOP), inheritance, polymorphism and dynamic memory management.

> 2nd semester university project

## Features
- ♟️ Complete chessboard – 8×8 board displayed using Unicode chess symbols.
- 👥 Two-player mode – local multiplayer with alternating turns.
- ♜ Piece movement – individual movement validation for all six chess piece types.
- ⚔️ Capturing – capturing opponent's pieces.
- ♚ Check detection – identifies when a king is under attack.
- 🛡️ King safety – prevents moves that leave the player's own king in check.
- 🔄 Castling – supports both kingside and queenside castling.
- 👑 Pawn promotion – promotion to a queen, rook, bishop or knight.
- 🏁 Checkmate and stalemate detection – automatically detects the end of the game.

## Screenshots

### Initial Position
![Initial chessboard](media/initial.png)

### Midgame
![Midgame gameplay](media/midgame.png)

### Checkmate
![Checkmate detection](media/checkmate.png)

## Technologies
- C++
- Object-Oriented Programming
- Inheritance and polymorphism
- Dynamic memory allocation
- Windows API

## Getting Started
### Requirements
- Windows
- C++ compiler (GCC, MinGW or MSVC)
- C++17 or newer

### Compilation

Clone the repository:

```bash
git clone <repository-url>
cd <repository-folder>
```

Compile the project using g++:

```bash
g++ -std=c++17 main.cpp -o Chess.exe
```

Run the application:

```bash
./Chess.exe
```

> Note: The application uses Windows-specific functions (Sleep, SetConsoleOutputCP and system("cls")), so it is currently designed for Windows.

## How to Play

The game starts with the standard chess starting position. White moves first, followed by Black.

### Enter moves using standard algebraic chess coordinates:

```text
e2 e4
```
First coordinate – starting square. 
Second coordinate – destination square.
Files: a–h.
Ranks: 1–8.

#### Example:

```text
Insert move coordinates (e.g. b1 c3): e2 e4
```

Invalid moves are rejected, and the current player gets another opportunity to move.

### Pawn Promotion

When a pawn reaches the opposite end of the board, choose a promotion piece:

#### Input	Piece
- Q	= Queen
- R	= Rook
- B	= Bishop
- N	= Knight

## Implemented Chess Rules
### Rule	Status
- [x] Standard piece movement
- [x] Pawn double-step
- [x] Capturing
- [x] Check detection
- [x] King safety
- [x] Kingside castling
- [x] Queenside castling
- [x] Pawn promotion
- [x] Checkmate detection
- [x] Stalemate detection
- [ ] En passant
- [ ] Threefold repetition
- [ ] Fifty-move rule

## Project Structure
```text
Chess/
│
├── main.cpp       # Main game loop and turn management
├── Board.hpp      # Board representation and game logic
├── Piece.hpp      # Chess piece classes and movement validation
│
└── README.md
```

### Object-Oriented Design

The project uses an abstract Piece base class with six derived classes:

Pawn, Knight, Bishop, Rook, Queen and King.

Each derived class implements its own movement validation through polymorphism. The Board class manages piece positions, move execution and game state.

## Future Improvements
- Implement en passant.
- Add draw detection by repetition and the fifty-move rule.
- Improve input validation.
- Add a graphical user interface.
- Introduce AI opponent functionality.
- Add unit tests for chess rules.
