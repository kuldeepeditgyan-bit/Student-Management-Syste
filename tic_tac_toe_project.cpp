#include <iostream>
#include <limits>
using namespace std;

void displayBoard(const char board[3][3]) {
    cout << "\n";
    for (int row = 0; row < 3; row++) {
        cout << " ";
        for (int col = 0; col < 3; col++) {
            cout << " " << board[row][col] << " ";
            if (col < 2) cout << "|";
        }
        cout << "\n";
        if (row < 2) cout << "  ---+---+---\n";
    }
    cout << "\n";
}

bool checkWin(const char board[3][3], char player) {
    // Check rows and columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player &&
            board[i][1] == player &&
            board[i][2] == player) return true;

        if (board[0][i] == player &&
            board[1][i] == player &&
            board[2][i] == player) return true;
    }

    // Check diagonals
    if (board[0][0] == player &&
        board[1][1] == player &&
        board[2][2] == player) return true;

    if (board[0][2] == player &&
        board[1][1] == player &&
        board[2][0] == player) return true;

    return false;
}

bool isDraw(const char board[3][3]) {
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (board[row][col] != 'X' && board[row][col] != 'O') {
                return false;
            }
        }
    }
    return true;
}

void playGame() {
    char board[3][3] = {
        {'1', '2', '3'},
        {'4', '5', '6'},
        {'7', '8', '9'}
    };

    char currentPlayer = 'X';
    int position;

    cout << "\n===== TIC TAC TOE =====\n";
    cout << "Player 1: X\nPlayer 2: O\n";
    cout << "Choose a position from 1 to 9.\n";

    while (true) {
        displayBoard(board);
        cout << "Player " << currentPlayer << ", enter your position: ";

        if (!(cin >> position)) {
            cout << "Please enter a valid number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (position < 1 || position > 9) {
            cout << "Invalid position. Choose a number from 1 to 9.\n";
            continue;
        }

        int row = (position - 1) / 3;
        int col = (position - 1) % 3;

        if (board[row][col] == 'X' || board[row][col] == 'O') {
            cout << "That position is already taken. Try again.\n";
            continue;
        }

        board[row][col] = currentPlayer;

        if (checkWin(board, currentPlayer)) {
            displayBoard(board);
            cout << "Congratulations! Player " << currentPlayer << " wins!\n";
            break;
        }

        if (isDraw(board)) {
            displayBoard(board);
            cout << "The game is a draw!\n";
            break;
        }

        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }
}

int main() {
    char choice;

    do {
        playGame();

        cout << "\nDo you want to play again? (y/n): ";
        cin >> choice;

        while (choice != 'y' && choice != 'Y' &&
               choice != 'n' && choice != 'N') {
            cout << "Please enter y or n: ";
            cin >> choice;
        }

    } while (choice == 'y' || choice == 'Y');

    cout << "\nThank you for playing Tic Tac Toe!\n";
    return 0;
}
