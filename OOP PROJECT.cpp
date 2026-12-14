#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cassert>

using namespace std;

class Board {
private:
    char grid[3][3];

public:
    Board() {
        reset();
    }

    void reset() {
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                grid[r][c] = ' ';
            }
        }
    }

    bool isValid(int r, int c) const {
        return r >= 0 && r < 3 && c >= 0 && c < 3;
    }

    bool isEmpty(int r, int c) const {
        return isValid(r, c) && grid[r][c] == ' ';
    }

    bool placeMark(int r, int c, char sym) {
        if (!isEmpty(r, c)) return false;
        grid[r][c] = sym;
        return true;
    }

    // undo a test move (used by AI)
    void removeMark(int r, int c) {
        if (isValid(r, c)) {
            grid[r][c] = ' ';
        }
    }

    char checkWinner() const {
        // check rows and columns
        for (int i = 0; i < 3; i++) {
            if (grid[i][0] != ' ' && grid[i][0] == grid[i][1] && grid[i][1] == grid[i][2])
                return grid[i][0];
            if (grid[0][i] != ' ' && grid[0][i] == grid[1][i] && grid[1][i] == grid[2][i])
                return grid[0][i];
        }

        // check diagonals
        if (grid[0][0] != ' ' && grid[0][0] == grid[1][1] && grid[1][1] == grid[2][2])
            return grid[0][0];
        if (grid[0][2] != ' ' && grid[0][2] == grid[1][1] && grid[1][1] == grid[2][0])
            return grid[0][2];

        return ' ';
    }

    bool isFull() const {
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                if (grid[r][c] == ' ') return false;
            }
        }
        return true;
    }

    bool isGameOver() const {
        return checkWinner() != ' ' || isFull();
    }

    void display() const {
        cout << "\n    1   2   3\n";
        cout << "  +---+---+---+\n";
        for (int r = 0; r < 3; r++) {
            cout << r + 1 << " |";
            for (int c = 0; c < 3; c++) {
                cout << " " << grid[r][c] << " |";
            }
            cout << "\n  +---+---+---+\n";
        }
    }
};

// AI Strategy interface
class Strategy {
public:
    virtual ~Strategy() {}
    virtual pair<int, int> getMove(Board& board, char aiSym) = 0;
};

// Easy level: pick any empty cell randomly
class RandomStrategy : public Strategy {
public:
    pair<int, int> getMove(Board& board, char aiSym) override {
        vector<pair<int, int>> empty;
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                if (board.isEmpty(r, c)) {
                    empty.push_back({r, c});
                }
            }
        }
        return empty[rand() % empty.size()];
    }
};

// Medium level: win if possible, block opponent, otherwise take center or random
class MediumStrategy : public Strategy {
private:
    RandomStrategy randomMove;

public:
    pair<int, int> getMove(Board& board, char aiSym) override {
        char opp = (aiSym == 'X') ? 'O' : 'X';

        // 1. try to win in one move
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                if (board.isEmpty(r, c)) {
                    board.placeMark(r, c, aiSym);
                    bool won = (board.checkWinner() == aiSym);
                    board.removeMark(r, c);
                    if (won) return {r, c};
                }
            }
        }

        // 2. block opponent if they are about to win
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                if (board.isEmpty(r, c)) {
                    board.placeMark(r, c, opp);
                    bool oppWon = (board.checkWinner() == opp);
                    board.removeMark(r, c);
                    if (oppWon) return {r, c};
                }
            }
        }

        // 3. take center or play randomly
        if (board.isEmpty(1, 1)) return {1, 1};
        return randomMove.getMove(board, aiSym);
    }
};

// Hard level: Minimax algorithm
class MinimaxStrategy : public Strategy {
private:
    int minimax(Board& board, int depth, bool isMax, char aiSym, char opp) {
        char winner = board.checkWinner();
        if (winner == aiSym) return 10 - depth;
        if (winner == opp) return depth - 10;
        if (board.isFull()) return 0;

        int best = isMax ? -100 : 100;

        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                if (board.isEmpty(r, c)) {
                    board.placeMark(r, c, isMax ? aiSym : opp);
                    int score = minimax(board, depth + 1, !isMax, aiSym, opp);
                    board.removeMark(r, c);

                    if (isMax) best = max(best, score);
                    else best = min(best, score);
                }
            }
        }
        return best;
    }

public:
    pair<int, int> getMove(Board& board, char aiSym) override {
        char opp = (aiSym == 'X') ? 'O' : 'X';
        int bestScore = -100;
        pair<int, int> bestMove = {-1, -1};

        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                if (board.isEmpty(r, c)) {
                    board.placeMark(r, c, aiSym);
                    int score = minimax(board, 0, false, aiSym, opp);
                    board.removeMark(r, c);

                    if (score > bestScore) {
                        bestScore = score;
                        bestMove = {r, c};
                    }
                }
            }
        }
        return bestMove;
    }
};

class Player {
protected:
    string name;
    char symbol;

public:
    Player(string n, char s) : name(n), symbol(s) {}
    virtual ~Player() {}

    string getName() const { return name; }
    char getSymbol() const { return symbol; }

    virtual pair<int, int> chooseMove(Board& board) = 0;
};

class HumanPlayer : public Player {
public:
    HumanPlayer(string n, char s) : Player(n, s) {}

    pair<int, int> chooseMove(Board& board) override {
        int r, c;
        while (true) {
            cout << name << " (" << symbol << ") enter row and col (1-3): ";
            cin >> r >> c;

            // handle non-numeric input
            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Please enter numbers only.\n";
                continue;
            }

            // convert 1-3 input to 0-2 array index
            if (board.isEmpty(r - 1, c - 1)) {
                return {r - 1, c - 1};
            }
            cout << "Invalid or taken cell, try again.\n";
        }
    }
};

class ComputerPlayer : public Player {
private:
    Strategy* strategy;

public:
    ComputerPlayer(string n, char s, Strategy* strat) : Player(n, s), strategy(strat) {}

    ~ComputerPlayer() {
        delete strategy;
    }

    pair<int, int> chooseMove(Board& board) override {
        cout << name << " (" << symbol << ") is playing...\n";
        return strategy->getMove(board, symbol);
    }
};

class Game {
private:
    Board board;
    Player* p1;
    Player* p2;
    int score1, score2, draws;
    bool p1First;

    int getChoice(string msg, int low, int high) {
        int x;
        while (true) {
            cout << msg;
            cin >> x;
            if (!cin.fail() && x >= low && x <= high) return x;
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid choice.\n";
        }
    }

    void deletePlayers() {
        delete p1;
        delete p2;
        p1 = nullptr;
        p2 = nullptr;
    }

public:
    Game() {
        p1 = nullptr;
        p2 = nullptr;
        score1 = score2 = draws = 0;
        p1First = true;
    }

    ~Game() {
        deletePlayers();
    }

    void setup() {
        deletePlayers();
        score1 = score2 = draws = 0;

        int mode = getChoice("\n1. Player vs Player\n2. Player vs Computer\nChoice: ", 1, 2);
        char s1 = (getChoice("Player 1 symbol (1 = X, 2 = O): ", 1, 2) == 1) ? 'X' : 'O';
        char s2 = (s1 == 'X') ? 'O' : 'X';

        p1 = new HumanPlayer("Player 1", s1);

        if (mode == 1) {
            p2 = new HumanPlayer("Player 2", s2);
        } else {
            int diff = getChoice("Difficulty (1 = Easy, 2 = Medium, 3 = Hard): ", 1, 3);
            Strategy* st = nullptr;
            if (diff == 1) st = new RandomStrategy();
            else if (diff == 2) st = new MediumStrategy();
            else st = new MinimaxStrategy();

            p2 = new ComputerPlayer("Computer", s2, st);
        }

        p1First = (getChoice("Who starts first? (1 = Player 1, 2 = Player 2): ", 1, 2) == 1);
    }

    void playRound() {
        board.reset();
        Player* current = p1First ? p1 : p2;

        while (!board.isGameOver()) {
            board.display();
            pair<int, int> move = current->chooseMove(board);
            board.placeMark(move.first, move.second, current->getSymbol());

            if (board.isGameOver()) break;
            current = (current == p1) ? p2 : p1;
        }

        board.display();
        char winner = board.checkWinner();

        if (winner == p1->getSymbol()) {
            cout << p1->getName() << " wins!\n";
            score1++;
        } else if (winner == p2->getSymbol()) {
            cout << p2->getName() << " wins!\n";
            score2++;
        } else {
            cout << "It's a draw!\n";
            draws++;
        }

        cout << "Score -> " << p1->getName() << ": " << score1
             << " | " << p2->getName() << ": " << score2
             << " | Draws: " << draws << "\n";
    }

    void start() {
        setup();
        while (true) {
            playRound();
            int op = getChoice("\n1. Next Round  2. Reset Score  3. Change Mode  4. Exit: ", 1, 4);
            if (op == 1) continue;
            else if (op == 2) score1 = score2 = draws = 0;
            else if (op == 3) setup();
            else break;
        }
    }
};

// basic test cases for win, draw, and AI blocking
void testCases() {
    Board b;
    b.placeMark(0, 0, 'X'); b.placeMark(0, 1, 'X'); b.placeMark(0, 2, 'X');
    assert(b.checkWinner() == 'X'); // row win

    b.reset();
    b.placeMark(0, 1, 'O'); b.placeMark(1, 1, 'O'); b.placeMark(2, 1, 'O');
    assert(b.checkWinner() == 'O'); // col win

    b.reset();
    b.placeMark(0, 0, 'X'); b.placeMark(1, 1, 'X'); b.placeMark(2, 2, 'X');
    assert(b.checkWinner() == 'X'); // diagonal win
    assert(!b.placeMark(0, 0, 'O')); // taken cell

    // draw board
    b.reset();
    char draw[3][3] = {{'X', 'O', 'X'}, {'X', 'O', 'O'}, {'O', 'X', 'X'}};
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            b.placeMark(r, c, draw[r][c]);
    assert(b.checkWinner() == ' ' && b.isFull());

    // AI block test
    b.reset();
    b.placeMark(0, 0, 'X'); b.placeMark(0, 1, 'X');
    MinimaxStrategy ai;
    assert(ai.getMove(b, 'O') == make_pair(0, 2));
}

int main() {
    srand(time(0));
    testCases();

    Game game;
    game.start();
    return 0;
}