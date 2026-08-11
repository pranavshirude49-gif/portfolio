/*
    ============================================================
     Project      : Sudoku Solver
     Internship   : CodeAlpha - C++ Programming (Task 3)
     Description  : Represents a Sudoku grid as a 9x9 2D array,
                     solves it using backtracking, and validates
                     row / column / 3x3 subgrid rules before
                     placing each number.
    ============================================================
*/

#include <iostream>
#include <iomanip>
#include <vector>

using namespace std;

const int SIZE = 9;
const int EMPTY_CELL = 0;

// ---------- Print the Sudoku grid nicely ----------
void printGrid(const vector<vector<int>> &grid) {
    for (int row = 0; row < SIZE; ++row) {
        if (row % 3 == 0 && row != 0) {
            cout << "------+-------+------\n";
        }
        for (int col = 0; col < SIZE; ++col) {
            if (col % 3 == 0 && col != 0) {
                cout << "| ";
            }
            if (grid[row][col] == EMPTY_CELL) {
                cout << ". ";
            } else {
                cout << grid[row][col] << " ";
            }
        }
        cout << "\n";
    }
}

// ---------- Check if placing 'num' at (row, col) is valid ----------
bool isValidPlacement(const vector<vector<int>> &grid, int row, int col, int num) {
    // Check the row
    for (int c = 0; c < SIZE; ++c) {
        if (grid[row][c] == num) return false;
    }

    // Check the column
    for (int r = 0; r < SIZE; ++r) {
        if (grid[r][col] == num) return false;
    }

    // Check the 3x3 subgrid
    int boxRowStart = (row / 3) * 3;
    int boxColStart = (col / 3) * 3;
    for (int r = boxRowStart; r < boxRowStart + 3; ++r) {
        for (int c = boxColStart; c < boxColStart + 3; ++c) {
            if (grid[r][c] == num) return false;
        }
    }

    return true;
}

// ---------- Find the next empty cell. Returns false if none left ----------
bool findEmptyCell(const vector<vector<int>> &grid, int &row, int &col) {
    for (row = 0; row < SIZE; ++row) {
        for (col = 0; col < SIZE; ++col) {
            if (grid[row][col] == EMPTY_CELL) {
                return true;
            }
        }
    }
    return false;
}

// ---------- Recursive backtracking solver ----------
bool solveSudoku(vector<vector<int>> &grid) {
    int row, col;

    // If there is no empty cell left, the puzzle is solved
    if (!findEmptyCell(grid, row, col)) {
        return true;
    }

    // Try numbers 1 to 9 in this empty cell
    for (int num = 1; num <= 9; ++num) {
        if (isValidPlacement(grid, row, col, num)) {
            grid[row][col] = num;               // place the number

            if (solveSudoku(grid)) {             // recurse
                return true;
            }

            grid[row][col] = EMPTY_CELL;         // backtrack
        }
    }

    return false; // triggers backtracking in the caller
}

// ---------- Basic validation that the entered puzzle itself is legal ----------
bool isInitialGridValid(const vector<vector<int>> &grid) {
    for (int row = 0; row < SIZE; ++row) {
        for (int col = 0; col < SIZE; ++col) {
            int num = grid[row][col];
            if (num == EMPTY_CELL) continue;

            // Temporarily clear the cell so isValidPlacement doesn't
            // compare the number against itself
            vector<vector<int>> temp = grid;
            temp[row][col] = EMPTY_CELL;

            if (!isValidPlacement(temp, row, col, num)) {
                return false;
            }
        }
    }
    return true;
}

// ---------- Read the 9x9 grid from user input ----------
vector<vector<int>> readGridFromUser() {
    vector<vector<int>> grid(SIZE, vector<int>(SIZE, EMPTY_CELL));

    cout << "Enter the Sudoku puzzle row by row.\n";
    cout << "Use 0 for empty cells. Separate numbers with spaces.\n";
    cout << "Example row: 5 3 0 0 7 0 0 0 0\n\n";

    for (int row = 0; row < SIZE; ++row) {
        while (true) {
            cout << "Row " << (row + 1) << ": ";
            bool validRow = true;

            for (int col = 0; col < SIZE; ++col) {
                int val;
                if (!(cin >> val) || val < 0 || val > 9) {
                    validRow = false;
                    cin.clear();
                    cin.ignore(10000, '\n');
                    break;
                }
                grid[row][col] = val;
            }

            if (validRow) break;
            cout << "  Invalid row. Enter exactly 9 numbers between 0 and 9.\n";
        }
    }

    return grid;
}

// ---------- A built-in sample puzzle (used if the user wants a demo) ----------
vector<vector<int>> getSamplePuzzle() {
    return {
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
}

int main() {
    cout << "============================================\n";
    cout << "             SUDOKU SOLVER\n";
    cout << "============================================\n";
    cout << "1. Enter my own puzzle\n";
    cout << "2. Use a sample puzzle (demo)\n";
    cout << "Enter your choice: ";

    int choice;
    cin >> choice;

    vector<vector<int>> grid;
    if (choice == 1) {
        grid = readGridFromUser();
    } else {
        grid = getSamplePuzzle();
        cout << "\nUsing sample puzzle:\n";
    }

    cout << "\n----- Puzzle -----\n";
    printGrid(grid);

    if (!isInitialGridValid(grid)) {
        cout << "\nERROR: The entered puzzle breaks Sudoku rules "
                "(duplicate number in a row, column, or box). Cannot solve.\n";
        return 1;
    }

    cout << "\nSolving...\n";

    if (solveSudoku(grid)) {
        cout << "\n----- Solved Puzzle -----\n";
        printGrid(grid);
    } else {
        cout << "\nNo solution exists for this puzzle.\n";
    }

    return 0;
}
