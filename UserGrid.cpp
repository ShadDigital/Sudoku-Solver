#include <array>
#include <iostream>
#include <string>

#include "UserGrid.h"

using namespace std;

void userSudokuInput() {
    cout << "Enter your Sudoku puzzle (use 0 for empty cells):" << endl;
    for (int row = 0; row < 9; row++) { // Loop through each row
        cout << "Row " << row + 1 << ": "; // Prompt user for input for each row
        for (int column = 0; column < 9; column++) {
            cout << "Column " << column + 1 << ": "; // Prompt user for input for each column
            cin >> sudoku[row][column]; // Read user input for each cell in the Sudoku grid
        }
    }

    cout << "Your Sudoku puzzle is:" << endl;
    for (int row = 0; row < 9; row++) { // Loop through each row to display the Sudoku grid
        for (int column = 0; column < 9; column++) {
            cout << sudoku[row][column] << " "; // Display each cell in the Sudoku grid
        }
        cout << endl;
    }
}