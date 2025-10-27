#include <iostream>
#include <vector>
using namespace std;

const int dx[4] = { -1, 0, 1, 0 }; // Верх, право, низ, лево
const int dy[4] = { 0, 1, 0, -1 };

int n, m;
vector<vector<int>> maze;
vector<vector<bool>> visited;
vector<pair<int, int>> path;

// Проверка выхода за границы и доступности клетки
bool isSafe(int x, int y) {
    return (x >= 0 && y >= 0 && x < n && y < m && maze[x][y] == 0 && !visited[x][y]);
}

// DFS функция поиска пути
bool dfs(int x, int y, int end_x, int end_y) {
    if (x == end_x && y == end_y) {
        path.push_back({ x, y });
        return true;
    }

    visited[x][y] = true;
    path.push_back({ x, y });

    for (int i = 0; i < 4; ++i) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (isSafe(nx, ny)) {
            if (dfs(nx, ny, end_x, end_y))
                return true;
        }
    }

    path.pop_back(); // Откатываем путь
    return false;
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "Введите размеры лабиринта (n m): ";
    cin >> n >> m;

    maze.resize(n, vector<int>(m));
    visited.resize(n, vector<bool>(m, false));

    cout << "Заполните лабиринт (0 - свободно, 1 - стена):\n";
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            cin >> maze[i][j];

    int startX, startY, endX, endY;

    cout << "Введите начальные координаты (x y): ";
    cin >> startX >> startY;

    cout << "Введите конечные координаты (x y): ";
    cin >> endX >> endY;

    if (maze[startX][startY] == 1 || maze[endX][endY] == 1) {
        cout << "Стартовая или конечная точка находится в стене!" << endl;
        return 1;
    }

    if (dfs(startX, startY, endX, endY)) {
        cout << "Путь найден:\n";
        for (auto p : path)
            cout << "(" << p.first << ", " << p.second << ") -> ";
        cout << "ГОТОВО" << endl;
    }
    else {
        cout << "Путь не найден." << endl;
    }

    return 0;
}
