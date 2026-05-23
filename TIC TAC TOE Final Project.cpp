#include <iostream>
#include <vector>
#include <chrono>
#include <thread>
#include <conio.h>
#include <map>

using namespace std;
using namespace std::chrono;

class Player {
public:
    string name;
    char symbol;
    int lives;
    int wins;

    Player(string n, char s, int l = 3) {
        name = n;
        symbol = s;
        lives = l;
        wins = 0;
    }

    virtual void loseLife() {
        lives--;
    }

    virtual void winRound() {
        wins++;
    }

    virtual ~Player() {}
};

class Game {
public:
    virtual void startGame() = 0;
    virtual ~Game() {}
};

class TicTacToe : public Game {
private:
    char board[3][3];
    vector<Player*>& players;
    int currentPlayerIndex;
    bool draw;

public:
    TicTacToe(vector<Player*>& p) : players(p), currentPlayerIndex(0), draw(false) {
        resetBoard();
    }

    void resetBoard() {
        char c = '1';
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                board[i][j] = c++;
    }

    void displayBoard() {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
        cout << "\n\n    T i c k   T a c   T o e   G a m e   " << endl;
        for (const auto& player : players) {
            cout << "\t" << player->name << " [" << player->symbol << "] Lives: " << player->lives << " Wins: " << player->wins << "\n";
        }

        cout << "\t\t     |     |     \n";
        cout << "\t\t  " << board[0][0] << "  |  " << board[0][1] << "  |  " << board[0][2] << "  \n";
        cout << "\t\t_____|_____|_____\n";
        cout << "\t\t     |     |     \n";
        cout << "\t\t  " << board[1][0] << "  |  " << board[1][1] << "  |  " << board[1][2] << "  \n";
        cout << "\t\t_____|_____|_____\n";
        cout << "\t\t     |     |     \n";
        cout << "\t\t  " << board[2][0] << "  |  " << board[2][1] << "  |  " << board[2][2] << "  \n";
        cout << "\t\t     |     |     \n";
    }

    bool isCellFree(int choice, int& row, int& col) {
        row = (choice - 1) / 3;
        col = (choice - 1) % 3;
        return board[row][col] != 'X' && board[row][col] != 'O' && board[row][col] != 'Z' && board[row][col] != 'Y';
    }

    bool checkGameOver() {
        for (int i = 0; i < 3; i++) {
            if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) return true;
            if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) return true;
        }

        if ((board[0][0] == board[1][1] && board[1][1] == board[2][2]) ||
            (board[0][2] == board[1][1] && board[1][1] == board[2][0]))
            return true;

        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (isCellFree((i * 3 + j + 1), i, j))
                    return false;

        draw = true;
        return true;
    }

    void playerTurn(Player* player) {
        int choice = -1, row, col;
        cout << "\n" << player->name << " [" << player->symbol << "] - Your turn!\n";
        cout << "You have 10 seconds to make a move (1-9):\n";

        for (int i = 10; i > 0; --i) {
            cout << "\rTime left: " << i << "s     " << flush;
            this_thread::sleep_for(seconds(1));

            if (_kbhit()) {
                char ch = _getch();
                if (isdigit(ch)) {
                    choice = ch - '0';
                    break;
                }
            }
        }

        if (choice < 1 || choice > 9) {
            cout << "\nTime's up or invalid input! " << player->name << " loses 1 life.\n";
            player->loseLife();
            this_thread::sleep_for(seconds(2));
            return;
        }

        if (isCellFree(choice, row, col)) {
            board[row][col] = player->symbol;
        } else {
            cout << "\nCell already filled! " << player->name << " loses 1 life.\n";
            player->loseLife();
            this_thread::sleep_for(seconds(2));
        }
    }

    void startGame() override {
        draw = false;
        while (true) {
            displayBoard();
            Player* player = players[currentPlayerIndex];

            if (player->lives <= 0) {
                cout << player->name << " is out of lives. Skipping turn.\n";
                this_thread::sleep_for(seconds(1));
                currentPlayerIndex = (currentPlayerIndex + 1) % players.size();
                continue;
            }

            playerTurn(player);

            if (checkGameOver()) {
                displayBoard();
                if (draw)
                    cout << "\nThe game is a draw!\n";
                else {
                    cout << "\n" << player->name << " [" << player->symbol << "] wins!\n";
                    player->winRound();
                }
                break;
            }

            currentPlayerIndex = (currentPlayerIndex + 1) % players.size();
        }
    }
};

int main() {
    vector<Player*> allPlayers = {
        new Player("Alice", 'X'),
        new Player("Bob", 'O'),
        new Player("Charlie", 'Z'),
        new Player("Derek", 'Y')
    };

    vector<string> history;
    int round = 1;

    while (allPlayers.size() > 1) {
        cout << "\n========= LEVEL " << round << " =========\n";
        this_thread::sleep_for(seconds(2));

        for (auto& p : allPlayers) p->lives = 3;

        TicTacToe game(allPlayers);
        game.startGame();

        Player* winner = nullptr;
        for (auto& p : allPlayers)
            if (p->lives > 0)
                winner = p;

        if (winner)
            history.push_back("Round " + to_string(round) + " - Winner: " + winner->name);

        int minLives = allPlayers[0]->lives;
        for (auto& p : allPlayers)
            if (p->lives < minLives)
                minLives = p->lives;

        for (auto it = allPlayers.begin(); it != allPlayers.end(); ++it) {
            if ((*it)->lives == minLives) {
                cout << "\n" << (*it)->name << " has been eliminated from the tournament.\n";
                delete *it;
                allPlayers.erase(it);
                break;
            }
        }

        round++;
        this_thread::sleep_for(seconds(2));
    }

    cout << "\n========= TOURNAMENT WINNER =========\n";
    cout << allPlayers[0]->name << " is the champion!\n";

    cout << "\nFinal Scoreboard:\n";
    for (const auto& p : allPlayers)
        cout << p->name << " | Total Rounds Won: " << p->wins << "\n";

    cout << "\nGame History:\n";
    for (const auto& h : history)
        cout << h << "\n";

    for (auto& p : allPlayers) delete p;
    return 0;
}