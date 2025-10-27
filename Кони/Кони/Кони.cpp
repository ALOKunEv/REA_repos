#include <iostream>
#include <iomanip>
using namespace std;

const int N = 8; // Размер доски

 Возможные ходы коня
int dx[8] = { 2, 1, -1, -2, -2, -1, 1, 2 };
int dy[8] = { 1, 2, 2, 1, -1, -2, -2, -1 };

 Проверка, находится ли позиция в пределах доски
bool isSafe(int x, int y, int board[N][N]) {
    return (x >= 0 && y >= 0 && x < N && y < N && board[x][y] == 0);
}

 Рекурсивная функция для поиска пути
bool knightTour(int x, int y, int moveCount, int board[N][N]) {
     Если все клетки посещены
    if (moveCount == N * N)
        return true;

     Пробуем все возможные ходы
    for (int i = 0; i < 8; ++i) {
        int next_x = x + dx[i];
        int next_y = y + dy[i];

        if (isSafe(next_x, next_y, board)) {
            board[next_x][next_y] = moveCount;
            if (knightTour(next_x, next_y, moveCount + 1, board))
                return true;
            else
                board[next_x][next_y] = 0; // Откатываем ход
        }
    }
    return false;
}

int main() {
    setlocale(LC_ALL, "Russian");
    int board[N][N] = { 0 }; // Инициализируем доску нулями

    int startX, startY;

    cout << "Введите начальные координаты коня (x y): ";
    cin >> startX >> startY;

     Проверяем корректность ввода
    if (startX < 0 || startY < 0 || startX >= N || startY >= N) {
        cout << "Неверные координаты!" << endl;
        return 1;
    }

    board[startX][startY] = 1; // Начальная позиция

     Вызываем обход
    if (knightTour(startX, startY, 2, board)) {
        cout << "Путь найден:" << endl;
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j)
                cout << setw(3) << board[i][j] << " ";
            cout << endl;
        }
    }
    else {
        cout << "Обход невозможен с заданной начальной позиции." << endl;
    }

    return 0;
}
//
//#include <iostream>
//#include <vector>
//#include <algorithm>
//using namespace std;
//
//const int N = 8; // Размер доски
//
//// Возможные ходы коня
//int dx[8] = { 2, 1, -1, -2, -2, -1, 1, 2 };
//int dy[8] = { 1, 2, 2, 1, -1, -2, -2, -1 };
//
//// Проверка, находится ли позиция в пределах доски
//bool isSafe(int x, int y, int board[N][N]) {
//    return (x >= 0 && y >= 0 && x < N && y < N && board[x][y] == 0);
//}
//
//// Функция подсчёта доступных ходов из клетки
//int countMoves(int x, int y, int board[N][N]) {
//    int count = 0;
//    for (int i = 0; i < 8; ++i) {
//        if (isSafe(x + dx[i], y + dy[i], board))
//            count++;
//    }
//    return count;
//}
//
//// Получение списка следующих ходов, отсортированных по количеству доступных ходов из них
//vector<pair<int, int>> getSortedMoves(int x, int y, int board[N][N]) {
//    vector<pair<int, int>> moves;
//
//    for (int i = 0; i < 8; ++i) {
//        int nx = x + dx[i];
//        int ny = y + dy[i];
//
//        if (isSafe(nx, ny, board)) {
//            int degree = countMoves(nx, ny, board);
//            moves.push_back({ degree, i }); // Сохраняем степень и индекс направления
//        }
//    }
//
//    // Сортируем по степени (минимум ходов впереди)
//    sort(moves.begin(), moves.end());
//
//    return moves;
//}
//
//// Основная функция обхода по правилу Варнсдорфа
//bool knightTourWarnsdorff(int startX, int startY, int board[N][N]) {
//    int x = startX, y = startY;
//    board[x][y] = 1;
//
//    for (int moveCount = 2; moveCount <= N * N; ++moveCount) {
//        vector<pair<int, int>> moves = getSortedMoves(x, y, board);
//
//        if (moves.empty()) {
//            cout << "Тупик на ходу " << moveCount - 1 << endl;
//            return false;
//        }
//
//        // Берём ход с минимальным числом последующих ходов
//        int bestMove = moves[0].second;
//        int nextX = x + dx[bestMove];
//        int nextY = y + dy[bestMove];
//
//        board[nextX][nextY] = moveCount;
//        x = nextX;
//        y = nextY;
//    }
//
//    return true;
//}
//
//int main() {
//    setlocale(LC_ALL, "Russian");
//
//    int board[N][N] = { 0 }; // Инициализируем доску нулями
//
//    int startX, startY;
//
//    cout << "Введите начальные координаты коня (x y): ";
//    cin >> startX >> startY;
//
//    if (startX < 0 || startY < 0 || startX >= N || startY >= N) {
//        cout << "Неверные координаты!" << endl;
//        return 1;
//    }
//
//    board[startX][startY] = 1;
//
//    if (knightTourWarnsdorff(startX, startY, board)) {
//        cout << "Путь найден:" << endl;
//        for (int i = 0; i < N; ++i) {
//            for (int j = 0; j < N; ++j)
//                cout << setw(3) << board[i][j] << " ";
//            cout << endl;
//        }
//    }
//    else {
//        cout << "Не удалось найти полный обход." << endl;
//    }
//
//    return 0;
}