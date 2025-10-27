#include <iostream>
#include <vector>
#include <algorithm>

void swapSegments(std::vector<int>& b, int m, int n, int p, int j) {
    // Вычисляем длины сегментов
    int i = n - m; // длина первого сегмента
    // Проверяем, не выходит ли длина второго сегмента за границы массива
    if (n + j > p) {
        std::cerr << "Длина второго сегмента выходит за границы массива!" << std::endl;
        return;
    }

    // Создаем временные векторы для хранения сегментов
    std::vector<int> temp1(b.begin() + m, b.begin() + n); // b[m:n]
    std::vector<int> temp2(b.begin() + n, b.begin() + n + j); // b[n:n+j]

    // Копируем элементы второго сегмента в первый сегмент
    for (int x = 0; x < j; ++x) {
        b[m + x] = temp2[x];
    }

    // Копируем элементы первого сегмента в второй сегмент
    for (int x = 0; x < i; ++x) {
        b[n + x] = temp1[x];
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    int m, n, p, j;

    std::cout << "Введите m, n, p: ";
    std::cin >> m >> n >> p;

    std::vector<int> b(p);
    std::cout << "Введите элементы массива b: ";
    for (int i = 0; i < p; i++) {
        std::cin >> b[i];
    }

    std::cout << "Введите длину второго сегмента (j): ";
    std::cin >> j;

    swapSegments(b, m, n, p, j);

    std::cout << "Результат обмена сегментов: ";
    for (int num : b) {
        std::cout << num << " ";
    }
    std::cout << std::endl;

    return 0;
}
