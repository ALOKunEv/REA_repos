#include <iostream>
#include <vector>
#include <windows.h>
using namespace std;



// Функция для отображения текущего состояния башен
void printTowers(vector<int> towers[], int n) {
    for (int i = 0; i < 3; i++) {
        cout << "Башня " << i + 1 << ": ";
        for (int j = 0; j < n; j++) {
            if (j < towers[i].size()) {
                cout << towers[i][j] << " ";
            }
            else {
                cout << "| ";
            }
        }
        cout << endl;
    }
    cout << "-------------------" << endl;
}

// Функция для перемещения диска
void moveDisk(vector<int> towers[], int from, int to) {
    if (!towers[from].empty()) {
        int disk = towers[from].back();
        towers[from].pop_back();
        towers[to].push_back(disk);
    }
}

// Рекурсивная функция для решения Ханойской башни
void hanoi(int n, vector<int> towers[], int from, int aux, int to) {
    if (n == 1) {
        moveDisk(towers, from, to);
        printTowers(towers, n);
        return;
    }

    hanoi(n - 1, towers, from, to, aux);
    moveDisk(towers, from, to);
    printTowers(towers, n);
    hanoi(n - 1, towers, aux, from, to);
}

int main() {
    setlocale(LC_ALL, "Russian");
    int n;
    cout << "Введите количество дисков: ";
    cin >> n;

    // Создаем три башни (вектора)
    vector<int> towers[3];

    // Инициализируем первую башню дисками
    for (int i = n; i > 0; i--) {
        towers[0].push_back(i);
    }

    cout << "Начальное состояние:" << endl;
    printTowers(towers, n);

    cout << "Процесс перемещения дисков:" << endl;
    hanoi(n, towers, 0, 1, 2);

    return 0;
}