#include <iostream>
#include <vector>
#include <chrono>
#include <algorithm>

const int N = 8;  // Размер доски N x N
int board[N][N];  // Доска для отслеживания посещенных полей

// Возможные смещения по x и y для хода коня
int dx[8] = { 2, 1, -1, -2, -2, -1, 1, 2 };
int dy[8] = { 1, 2, 2, 1, -1, -2, -2, -1 };

// Функция проверки, что ход не выходит за пределы доски и поле еще не посещено
bool isSafe(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && board[x][y] == -1);
}

// Функция для подсчета количества возможных ходов из текущей позиции (эвристика Варнсдорфа)
int countNextMoves(int x, int y) {
    int count = 0;
    for (int i = 0; i < 8; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        if (isSafe(nx, ny)) count++;
    }
    return count;
}

// Рекурсивная функция поиска пути коня
bool solveKnightTour(int x, int y, int moveCount) {
    if (moveCount == N * N) return true;  // Все клетки посещены

    // Создаем вектор возможных ходов с информацией о числе следующих ходов для каждого из них
    std::vector<std::pair<int, int>> moves;
    for (int i = 0; i < 8; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        if (isSafe(nx, ny)) {
            int degree = countNextMoves(nx, ny);
            moves.push_back({ degree, i });  // Сохраняем степень и направление
        }
    }

    // Сортируем возможные ходы по числу следующих ходов (эвристика Варнсдорфа)
    std::sort(moves.begin(), moves.end());

    // Пробуем каждый ход в порядке возрастания числа следующих ходов
    for (auto move : moves) {
        int i = move.second;
        int nx = x + dx[i];
        int ny = y + dy[i];
        board[nx][ny] = moveCount;  // Делаем ход
        if (solveKnightTour(nx, ny, moveCount + 1)) return true;
        board[nx][ny] = -1;  // Отменяем ход
    }

    return false;  // Если ни один из ходов не подходит
}

// Инициализация доски и запуск алгоритма
void startKnightTour(int startX, int startY) {
    // Инициализируем доску значениями -1 (непосещенные клетки)
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            board[i][j] = -1;

    // Начинаем обход с начальной позиции
    board[startX][startY] = 0;
    if (solveKnightTour(startX, startY, 1)) {
        // Если путь найден, выводим его
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++)
                std::cout << board[i][j] << "\t";
            std::cout << std::endl;
        }
    }
    else {
        std::cout << "Решение не найдено." << std::endl;
    }
}

int main() {
    int startX = 0;  // Начальная позиция по x
    int startY = 0;  // Начальная позиция по y
    auto start = chrono::high_resolution_clock::now();

    startKnightTour(startX, startY);
    auto end = chrono::high_resolution_clock::now(); 
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
    cout << "Время выполнения: " << duration.count() << " мкс" << endl;
    return 0;
}