#include <iostream>
#include <string>
#include <array>
#include <unistd.h> // For sleep function
#include <thread> // For sleep function
#include <chrono> // For sleep function

#include "UserGrid.h"

using namespace std;

array<array<int, 9>, 9> sudoku = {{ // Initial Sudoku puzzle
    {5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 6, 0},
    {8, 0, 0, 0, 6, 0, 0, 0, 3},
    {4, 0, 0, 8, 0, 3, 0, 0, 1},
    {7, 0, 0, 0, 2, 0, 0, 0, 6},
    {0, 6, 0, 0, 0, 0, 2, 8, 0},
    {0, 0, 0, 4, 1, 9, 0, 0, 5},
    {0, 0, 0, 0, 8, 0, 0, 7, 9}
}};

bool validChecker(int row, int column, int number); // Function prototype for validChecker

bool solveSudoku() {
    for (int row = 0; row < 9; row++) {
        for (int column = 0; column < 9; column++) {
            if (sudoku[row][column] == 0) { // Find an empty cell
                for (int number = 1; number <= 9; number++) {
                    if (validChecker(row, column, number)) {
                        sudoku[row][column] = number; // Temporarily place the number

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

    int calc_row = (row / 3) * 3; // Calculate the starting row of the 3x3 subgrid
    int calc_column = (column / 3) * 3; // Calculate the starting column of the 3x3 subgrid

    // Check the 3x3 subgrid for the number
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (sudoku[calc_row + r][calc_column + c] == number) {
                return false; // Number already exists in the 3x3 subgrid
            }
        }
    }

    return true; // Number is valid for placement
}

int main() {
    cout << "By: (ProgTerminal) Shadrack Vithanage Don\n" << endl;
    cout << "Welcome to the Sudoku Solver!" << endl;
    cout << "You can input your own Sudoku puzzle or use the default one." << endl;
    cout << "Would you like to input your own puzzle? (y/n): ";
    char choice;
    cin >> choice;

    if (choice == 'y' || choice == 'Y') {
        userSudokuInput();
    }

    sleep(0.5); // Pause for a moment before solving
    cout << "Attempting to solve the Sudoku puzzle..." << endl;

    auto start = chrono::high_resolution_clock::now(); // Start timing the solving process

    if (solveSudoku()) { // Attempt to solve the Sudoku puzzle
        cout << "Solved Sudoku:" << endl;
        for (const auto& row : sudoku) { // Print the solved Sudoku grid
            for (const auto& cell : row) {
                cout << cell << " ";
            }
            cout << endl;
        }
    } else {
        cout << "No solution exists." << endl;
    }

    auto end = chrono::high_resolution_clock::now(); // End timing the solving process
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start); // Calculate the duration
    cout << "Solving time: " << duration.count() << " ms" << endl;

    return 0;
}