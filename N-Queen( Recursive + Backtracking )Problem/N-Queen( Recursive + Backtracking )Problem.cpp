#include <iostream>
#include <vector>
using namespace std;

// Function to check if placing a queen is safe at board[row][col]
bool isSafe(vector<string> &board, int row, int col, int n) {
    // Check same column above
    for (int i = 0; i < row; i++) {
        if (board[i][col] == 'Q') return false;
    }

    // Check upper-left diagonal
    for (int i = row - 1, j = col - 1; i >= 0 && j >= 0; i--, j--) {
        if (board[i][j] == 'Q') return false;
    }

    // Check upper-right diagonal
    for (int i = row - 1, j = col + 1; i >= 0 && j < n; i--, j++) {
        if (board[i][j] == 'Q') return false;
    }

    return true;
}

// Recursive function to solve N-Queens problem
void solveNQueensRec(int row, vector<string> &board, int n, vector<vector<string>> &ans) {
    // Base case: if all queens are placed, add board to answers
    if (row == n) {
        ans.push_back(board);
        return;
    }

    // Try placing queen in every column for current row
    for (int col = 0; col < n; col++) {
        if (isSafe(board, row, col, n)) {
            board[row][col] = 'Q';            // Place queen
            solveNQueensRec(row + 1, board, n, ans); // Recurse for next row
            board[row][col] = '.';            // Backtrack
        }
    }
}

// Main function to return all N-Queen solutions
vector<vector<string>> solveNQueens(int n) {
    vector<vector<string>> ans;
    vector<string> board(n, string(n, '.'));
    solveNQueensRec(0, board, n, ans);
    return ans;
}

int main() {
    int n;
    cout << "Enter number of queens: ";
    cin >> n;

    vector<vector<string>> solutions = solveNQueens(n);

    cout << "\nTotal solutions found: " << solutions.size() << "\n\n";
    for (auto &board : solutions) {
        for (auto &row : board) {
            cout << row << "\n";
        }
        cout << "\n";
    }

    return 0;
}
