#include <iostream>
#include <sstream>
#include <string>

using namespace std;

class TicTacToe {
private:
    char board[9];
    int currentPlayer;

    void display() const {
        cout << "\n-- Tic Tac Toe -- CSIE@CGU\n";
        cout << "Player 1 (X) - Player 2 (O)\n\n";

        for (int row = 0; row < 3; ++row) {
            cout << "       |       |\n";
            cout << "   " << board[row * 3]
                 << "   |   " << board[row * 3 + 1]
                 << "   |   " << board[row * 3 + 2] << '\n';
            cout << "       |       |\n";

            if (row < 2) {
                cout << "-------+-------+-------\n";
            }
        }

        cout << '\n';
    }

    bool inputMove() {
        string line;

        while (true) {
            cout << "Player " << currentPlayer
                 << ", 請輸入 [1-9] 的數字: " << flush;

            if (!getline(cin, line)) {
                return false;
            }

            istringstream input(line);
            int position;
            char extra;

            // 檢查是否為整數，以及是否包含多餘字元。
            if (!(input >> position) || (input >> extra)) {
                cout << "請重新輸入下一步\n";
                continue;
            }

            // 檢查輸入範圍。
            if (position < 1 || position > 9) {
                cout << "請重新輸入下一步\n";
                continue;
            }

            int index = position - 1;

            // 檢查位置是否已被占用。
            if (board[index] == 'X' || board[index] == 'O') {
                cout << "請重新輸入下一步\n";
                continue;
            }

            board[index] = (currentPlayer == 1) ? 'X' : 'O';
            return true;
        }
    }

    bool hasWinner() const {
        const int winningLines[8][3] = {
            {0, 1, 2},
            {3, 4, 5},
            {6, 7, 8},
            {0, 3, 6},
            {1, 4, 7},
            {2, 5, 8},
            {0, 4, 8},
            {2, 4, 6}
        };

        for (int i = 0; i < 8; ++i) {
            int a = winningLines[i][0];
            int b = winningLines[i][1];
            int c = winningLines[i][2];

            if (board[a] == board[b] && board[b] == board[c]) {
                return true;
            }
        }

        return false;
    }

    bool isFull() const {
        for (int i = 0; i < 9; ++i) {
            if (board[i] != 'X' && board[i] != 'O') {
                return false;
            }
        }

        return true;
    }

public:
    TicTacToe() : currentPlayer(1) {
        for (int i = 0; i < 9; ++i) {
            board[i] = '1' + i;
        }
    }

    void play() {
        display();

        while (true) {
            if (!inputMove()) {
                cout << "\n輸入已結束。\n";
                return;
            }

            display();

            if (hasWinner()) {
                cout << "==>Player " << currentPlayer << " win!\n";
                return;
            }

            if (isFull()) {
                cout << "==>Game draw!\n";
                return;
            }

            currentPlayer = (currentPlayer == 1) ? 2 : 1;
        }
    }
};

int main() {
    TicTacToe game;
    game.play();

    return 0;
}
