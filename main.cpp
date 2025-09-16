#include <iostream>
using namespace std;

const int SIZE = 9;

int board[SIZE][SIZE] = {
    {5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 6, 0},
    {8, 0, 0, 0, 6, 0, 0, 0, 3},
    {4, 0, 0, 8, 0, 3, 0, 0, 1},
    {7, 0, 0, 0, 2, 0, 0, 0, 6},
    {0, 6, 0, 0, 0, 0, 2, 8, 0},
    {0, 0, 0, 4, 1, 9, 0, 0, 5},
    {0, 0, 0, 0, 8, 0, 0, 7, 9}
};

void printBoard() {
    cout << "-------------------------\n";
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (j == 0) cout << "| ";
            cout << (board[i][j] ? board[i][j] : '.') << " ";
            if ((j + 1) % 3 == 0) cout << "| ";
        }
        cout << endl;
        if ((i + 1) % 3 == 0)
            cout << "-------------------------\n";
    }
}

bool isValid(int row, int col, int num) {
    for (int i = 0; i < SIZE; i++) {
        if (board[row][i] == num ||board[i][col] == num)
            return false;
    }
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[startRow + i][startCol + j] == num)
                return false;
    return true;
}

bool isComplete() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == 0)
                return false;
    return true;
}

int main() {
    cout << "===== SUDOKU GAME =====\n";
    cout << "Enter 0 0 0 to exit the game.\n";

    while (true) {
        printBoard();
        int row, col, num;
        cout << "Enter row (1-9), column (1-9), and number (1-9): ";
        cin >> row >> col >> num;

        // Exit condition
        if (row == 0 && col == 0 && num == 0) {
            cout << "Game exited by user.\n";
            break;
        }

        row--; col--;

        if (row < 0 || row >= 9 || col < 0 || col >= 9 || num < 1 || num > 9) {
            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (board[row][col] != 0) {
            cout << "Cell already filled. Try a different cell.\n";
            continue;
        }

        if (isValid(row, col, num)) {
            board[row][col] = num;
        } else {
            cout << "Invalid move. Number conflicts with row/column/box.\n";
        }

        if (isComplete()) {
            printBoard();
            cout << "🎉 Congratulations! You completed the Sudoku!\n";
            break;
        }
    }

    return 0;
}
