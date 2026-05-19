#include <iostream>
using namespace std;

int N;
int **board;
int solutionCount = 0;

bool isSafe(int row, int col) {

    for (int k = 0; k <= row; k++) {

        if (
            board[row - k][col] == 1 ||                        // column
            (col - k >= 0 && board[row - k][col - k] == 1) ||  // left diag
            (col + k < N && board[row - k][col + k] == 1)      // right diag
        )
            return false;
    }

    return true;
}

void printBoard() {
    solutionCount++;
    cout << "\nSolution " << solutionCount << ":\n";
    for (int i = 0; i < N; i++) {
        cout << "  Row " << i + 1 << " : [ ";
        for (int j = 0; j < N; j++)
            cout << (board[i][j] ? "Q" : ".") << " ";
        cout << "]\n";
    }
}

void solve(int row) {
    // All queens placed
    if (row == N) {
        printBoard();
        return;
    }

    for (int col = 0; col < N; col++) {
        if (isSafe(row, col)) {
            board[row][col] = 1;
            solve(row + 1);       // Try next row
            board[row][col] = 0;  // Backtrack
        }
    }
}

int main() {
     do {
    cout << "Enter board size (e.g. 4, 6, 8): ";

    // 🔸 check if input is integer
    if (!(cin >> N)) {
        cout << "Invalid input! Only integers allowed.\n";

        cin.clear(); // error clear karo
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // buffer clean karo
        continue;
    }

    // 🔸 range check
    if (N <= 0) {
        cout << "Invalid size\n";
    }

    if (N > 8) {
        cout << "Don't put N more than 8, device not efficient\n\n";
    }

} while (N > 8 || N <= 0);

    // Dynamic board
    board = new int*[N];
    for (int i = 0; i < N; i++) {
        board[i] = new int[N];
        for (int j = 0; j < N; j++)
            board[i][j] = 0;
    }

    solve(0);

    if (solutionCount == 0)
        cout << "No solution found\n";
    else
        cout << "\nTotal solutions: " << solutionCount << "\n";

    return 0;
}

