#include <iostream>
#include <vector>
using namespace std;

#define N 8

// Print the board
void printBoard(vector<vector<int>>& board) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << (board[i][j] ? "Q " : ". ");
        }
        cout << endl;
    }
    cout << endl;
}

// Check if queen can be placed at board[row][col]
bool isSafe(vector<vector<int>>& board, int row, int col) {
    // Check row on left side
    for (int i = 0; i < col; i++)
        if (board[row][i])
            return false;
    
    // Check upper diagonal on left side
    for (int i = row, j = col; i >= 0 && j >= 0; i--, j--)
        if (board[i][j])
            return false;
    
    // Check lower diagonal on left side
    for (int i = row, j = col; i < N && j >= 0; i++, j--)
        if (board[i][j])
            return false;
    
    return true;
}

// Solve N Queens problem using backtracking
bool solveNQueens(vector<vector<int>>& board, int col) {
    // Base case: all queens placed
    if (col >= N)
        return true;
    
    // Try placing queen in all rows of current column
    for (int i = 0; i < N; i++) {
        if (isSafe(board, i, col)) {
            board[i][col] = 1;  // Place queen
            
            // Recur to place rest of queens
            if (solveNQueens(board, col + 1))
                return true;
            
            board[i][col] = 0;  // Backtrack
        }
    }
    
    return false;  // No solution found
}

int main() {
    vector<vector<int>> board(N, vector<int>(N, 0));
    
    cout << "8 Queens Problem Solution:\n\n";
    
    if (solveNQueens(board, 0)) {
        printBoard(board);
        cout << "Solution found successfully!" << endl;
    } else {
        cout << "No solution exists" << endl;
    }
    
    return 0;
}

/*
Sample Output:
8 Queens Problem Solution:

Q . . . . . . . 
. . . . Q . . . 
. . . . . . . Q 
. . . . . Q . . 
. . Q . . . . . 
. . . . . . Q . 
. Q . . . . . . 
. . . Q . . . . 

Solution found successfully!
*/
