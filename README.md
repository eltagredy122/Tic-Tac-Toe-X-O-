# Tic-Tac-Toe (X-O) — C++ OOP Project

A console-based Tic-Tac-Toe game implemented in C++ applying core Object-Oriented Programming principles and the Strategy design pattern.

## Features
- **Game Modes:** Player vs Player (PvP) and Player vs Computer (PvC).
- **Three AI Difficulty Levels:**
  - **Easy (`RandomStrategy`):** Picks a random valid empty cell.
  - **Medium (`MediumStrategy`):** Wins immediately if possible, blocks the opponent's winning move, takes the center, or falls back to a random move.
  - **Hard (`MinimaxStrategy`):** Unbeatable AI powered by the Minimax algorithm.
- **Game Controls:** Symbol selection (`X` or `O`), choice of starting player, input validation, scoreboard tracking, and score reset.
- **Automated Unit Tests:** Built-in `testCases()` verifying row, column, and diagonal wins, draws, invalid moves, and AI blocking.

## OOP Concepts Applied
- **Encapsulation:** `Board` hides the `3x3` `grid` array as `private` and only allows validated modifications via `placeMark()` and `removeMark()`.
- **Abstraction:** `Player` and `Strategy` are abstract classes defining pure virtual functions (`chooseMove()` and `getMove()`).
- **Inheritance:** `HumanPlayer` and `ComputerPlayer` inherit from `Player`; `RandomStrategy`, `MediumStrategy`, and `MinimaxStrategy` inherit from `Strategy`.
- **Polymorphism:** `Game::playRound()` interacts with players through `Player*` pointers, resolving `chooseMove()` dynamically at runtime.

## UML Class Diagram

```mermaid
classDiagram
    class Board {
        -char grid[3][3]
        +Board()
        +reset() void
        +isValid(r: int, c: int) bool
        +isEmpty(r: int, c: int) bool
        +placeMark(r: int, c: int, sym: char) bool
        +removeMark(r: int, c: int) void
        +checkWinner() char
        +isFull() bool
        +isGameOver() bool
        +display() void
    }

    class Strategy {
        <<interface>>
        +~Strategy()
        +getMove(board: Board, aiSym: char)* pair~int, int~
    }

    class RandomStrategy {
        +getMove(board: Board, aiSym: char) pair~int, int~
    }

    class MediumStrategy {
        -RandomStrategy randomMove
        +getMove(board: Board, aiSym: char) pair~int, int~
    }

    class MinimaxStrategy {
        -minimax(board: Board, depth: int, isMax: bool, aiSym: char, opp: char) int
        +getMove(board: Board, aiSym: char) pair~int, int~
    }

    class Player {
        <<abstract>>
        #string name
        #char symbol
        +Player(n: string, s: char)
        +~Player()
        +getName() string
        +getSymbol() char
        +chooseMove(board: Board)* pair~int, int~
    }

    class HumanPlayer {
        +HumanPlayer(n: string, s: char)
        +chooseMove(board: Board) pair~int, int~
    }

    class ComputerPlayer {
        -Strategy* strategy
        +ComputerPlayer(n: string, s: char, strat: Strategy*)
        +~ComputerPlayer()
        +chooseMove(board: Board) pair~int, int~
    }

    class Game {
        -Board board
        -Player* p1
        -Player* p2
        -int score1
        -int score2
        -int draws
        -bool p1First
        -getChoice(msg: string, low: int, high: int) int
        -deletePlayers() void
        +Game()
        +~Game()
        +setup() void
        +playRound() void
        +start() void
    }

    Strategy <|.. RandomStrategy
    Strategy <|.. MediumStrategy
    Strategy <|.. MinimaxStrategy
    MediumStrategy *-- RandomStrategy
    Player <|-- HumanPlayer
    Player <|-- ComputerPlayer
    ComputerPlayer *-- Strategy
    Game *-- Board
    Game *-- Player
```

## Minimax Algorithm Explanation
The Hard difficulty uses **Minimax**, a recursive backtracking algorithm for two-player zero-sum games:
1. **Game Tree Exploration:** Starting from the current board, `minimax()` simulates every valid move, alternates turns between the AI (`isMax = true`) and the opponent (`isMax = false`), and undoes each move using `removeMark()` after evaluating it.
2. **Terminal State Scoring:**
   - **AI Wins:** Returns `10 - depth` so the AI prefers winning in fewer moves.
   - **Opponent Wins:** Returns `depth - 10` so the AI delays losing as long as possible.
   - **Draw:** Returns `0`.
3. **Optimal Decision:** The maximizing player selects the move with the highest score, while the minimizing player selects the lowest score, guaranteeing optimal play that never loses.

## How to Build and Run

```bash
g++ -std=c++17 main.cpp -o tictactoe
./tictactoe
```

## Team Members
1. يحيى محمد الشحات محمد التجريدى
2. عمار مصطفى محمد السيد عبدالواحد
3. ياسر محمد عبدالحى العيسوى الجعب
4. عبير حمدى مصباح ابراهيم دسوقى
5. مريم خالد فوزى مصطفى الصباغ
6. محمد عادل شندى عبدالحميد القصاص
