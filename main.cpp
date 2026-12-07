#include <iostream>
#include <string>
#include <array>

using namespace std;

array<array<int, 9>, 9> sudoku = {{
    {5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 6, 0},
    {8, 0, 0, 0, 6, 0, 0, 0, 3},
    {4, 0, 0, 8, 0, 3, 0, 0, 1},
    {7, 0, 0, 0, 2, 0, 0, 0, 6},
    {0, 6, 0, 0, 0, 0, 2, 8, 0},
    {0, 0, 0, 4, 1, 9 ,0 ,0 ,5},
    {0 ,0 ,0 ,0 ,8 ,0 ,0 ,7 ,9}
}};

bool validChecker(int row, int column, int number);

bool solveSudoku() {
    for (int row = 0; row < 9; row++) {
        for (int column = 0; column < 9; column++) {
            if (sudoku[row][column] == 0) { // Find an empty cell
                for (int number = 1; number <= 9; number++) {
                    if (validChecker(row, column, number)) {
                        sudoku[row][column] = number; // Place the number

                        if (solveSudoku()) { // Recursively try to solve the rest
                            return true;
                        }

                        sudoku[row][column] = 0; // Backtrack if not solvable
                    }
                }
                return false; // No valid number found, trigger backtracking
            }
        }
    }
    return true; // Solved
}

bool validChecker(int row, int column, int number) {
    for (int i = 0; i < 9; i++) {
        if (sudoku[row][i] == number) {
            return false; // Number already exists in the row
        }
    }

    for (int i = 0; i < 9; i++) {
        if (sudoku[i][column] == number) {
            return false; // Number already exists in the column
        }
    }

    int calc_row = (row / 3) * 3;
    int calc_column = (column / 3) * 3;

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (sudoku[calc_row + r][calc_column + c] == number) {
                return false; // Number already exists in the 3x3 subgrid
            }
        }
    }

    return true;
}

int main() {
    if (solveSudoku()) {
        cout << "Solved Sudoku:" << endl;
        for (const auto& row : sudoku) {
            for (const auto& cell : row) {
                cout << cell << " ";
            }
            cout << endl;
        }
    } else {
        cout << "No solution exists." << endl;
    }

    return 0;
}