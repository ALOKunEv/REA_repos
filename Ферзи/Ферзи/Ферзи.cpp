#include <iostream>
#include <vector>
using namespace std;

bool isSafe(int row, int col, const vector<int>& queens) {
    for (int i = 0; i < row; ++i) {
        int queenCol = queens[i];
        if (queenCol == col) return false;
        if (abs(row - i) == abs(col - queenCol)) return false;
    }
    return true;
}

bool solveNQueens(int row, int n, vector<int>& queens) {
    if (row == n) return true;

    for (int col = 0; col < n; ++col) {
        if (isSafe(row, col, queens)) {
            queens[row] = col;
            if (solveNQueens(row + 1, n, queens))
                return true;
        }
    }

    return false;
}

void printBoard(const vector<int>& queens, int n) {
    for (int row = 0; row < n; ++row) {
        for (int col = 0; col < n; ++col) {
            if (queens[row] == col)
                cout << "Q ";
            else
                cout << ". ";
        }
        cout << endl;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    int n;
    cout << "Введите размер доски (n): ";
    cin >> n;

    vector<int> queens(n, -1); // queens[row] = column

    if (solveNQueens(0, n, queens)) {
        cout << "Найдено расположение " << n << " ферзей:\n";
        printBoard(queens, n);
    }
    else {
        cout << "Не удалось найти расположение ферзей для n = " << n << endl;
    }

    return 0;
}
