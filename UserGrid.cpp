#include <array>
#include <iostream>
#include <string>

#include "UserGrid.h"

using namespace std;

void userSudokuInput() {
    cout << "Enter your Sudoku puzzle (use 0 for empty cells):" << endl;
    for (int row = 0; row < 9; row++) {
        cout << "Row " << row + 1 << ": ";
        for (int column = 0; column < 9; column++) {
            cout << "Column " << column + 1 << ": ";
            cin >> sudoku[row][column];
        }
    }

    cout << "Your Sudoku puzzle is:" << endl;
    for (int row = 0; row < 9; row++) {
        for (int column = 0; column < 9; column++) {
            cout << sudoku[row][column] << " ";
        }
        cout << endl;
    }
}