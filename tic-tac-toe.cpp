#include <iostream>
using namespace std;

const int MAX_SIZE = 9; // Maximum size for the board

char board[MAX_SIZE][MAX_SIZE]; // 2D array for Tic Tac Toe board
int boardSize; // Variable to store board size

// Function to initialize the board with empty spaces
void initializeBoard() {
    for (int i = 0; i < boardSize; i++) {
        for (int j = 0; j < boardSize; j++) {
            board[i][j] = ' ';
        }
    }
}

// Function to display the Tic Tac Toe board
void displayBoard() {
    for (int i = 0; i < boardSize; i++) {
        for (int j = 0; j < boardSize; j++) {
            cout << board[i][j];
            if (j < boardSize - 1) {
                cout << " | ";
            }
        }
        cout << endl;
        if (i < boardSize - 1) {
            for (int k = 0; k < boardSize * 4 - 1; k++) {
                cout << "-";
            }
            cout << endl;
        }
    }
}

// Function to check if the game is over (win or draw)
bool isGameOver(char symbol) {
    // Check rows and columns for a win
    for (int i = 0; i < boardSize; i++) {
        bool winRow = true, winCol = true;
        for (int j = 0; j < boardSize; j++) {
            if (board[i][j] != symbol) {
                winRow = false;
            }
            if (board[j][i] != symbol) {
                winCol = false;
            }
        }
        if (winRow || winCol) {
            return true;
        }
    }

    // Check diagonals for a win
    bool winDiagonal1 = true, winDiagonal2 = true;
    for (int i = 0; i < boardSize; i++) {
        if (board[i][i] != symbol) {
            winDiagonal1 = false;
        }
        if (board[i][boardSize - i - 1] != symbol) {
            winDiagonal2 = false;
        }
    }
    if (winDiagonal1 || winDiagonal2) {
        return true;
    }

    return false;
}

// Function to check if a move is valid
bool isValidMove(int row, int col) {
    return (row >= 0 && row < boardSize && col >= 0 && col < boardSize && board[row][col] == ' ');
}

// Function to perform a player's move
void makeMove(char playerSymbol) {
    int row, col;
    do {
        cout << "Enter row (0-" << boardSize - 1 << ") and column (0-" << boardSize - 1 << ") for player " << playerSymbol << ": ";
        cin >> row >> col;
    } while (!isValidMove(row, col));
    board[row][col] = playerSymbol;
}

int main() {
    cout << "Enter the size of the board (3 or more): ";
    cin >> boardSize;

    if (boardSize < 3 || boardSize > MAX_SIZE) {
        cout << "Board size should be between 3 and " << MAX_SIZE << "." << endl;
        return 1;
    }


    initializeBoard();
    char currentPlayer = 'X';
    bool gameEnd = false;
    bool xWins = false;
    bool oWins = false;

    while (!gameEnd) {
       displayBoard();
        makeMove(currentPlayer);

        if (isGameOver(currentPlayer)) {
            if (currentPlayer == 'X') {
                xWins = true;
            } else {
                oWins = true;
            }
            gameEnd = true;
        } else if (currentPlayer == 'X') {
            currentPlayer = 'O';
        } else {
            currentPlayer = 'X';
        }
    }

    displayBoard();

    if (xWins && oWins) {
        cout << "It's a draw!" << endl;
    } else if (xWins) {
        cout << "Game over. Player X wins!" << endl;
    } else {
        cout << "Game over. Player O wins!" << endl;
    }

    return 0;
}
