#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <algorithm>

using namespace std;

// Функция для получения значения разряда
int getDigit(int number, int digitPosition, int base) {
    return (number / digitPosition) % base;
}

// Стабильная сортировка подсчётом для одного разряда
void countingSort(vector<int>& arr, int digitPosition, int base) {
    int n = arr.size();
    vector<int> output(n);       // Выходной массив
    vector<int> count(base, 0); // Массив подсчёта

    // Подсчёт частоты элементов
    for (int i = 0; i < n; i++) {
        int digit = getDigit(arr[i], digitPosition, base);
        count[digit]++;
    }

    // Изменение count для получения индексов
    for (int i = 1; i < base; i++) {
        count[i] += count[i - 1];
    }

    // Построение выходного массива
    for (int i = n - 1; i >= 0; i--) {
        int digit = getDigit(arr[i], digitPosition, base);
        output[--count[digit]] = arr[i];
    }

    // Копирование отсортированного массива обратно
    for (int i = 0; i < n; i++) {
        arr[i] = output[i];
    }
}

// Основная функция поразрядной сортировки
void radixSort(vector<int>& arr) {
    int maxElement = *max_element(arr.begin(), arr.end());
    int base = 10;

    // Применение сортировки подсчётом для каждого разряда
    for (int digitPosition = 1; maxElement / digitPosition > 0; digitPosition *= base) {
        countingSort(arr, digitPosition, base);
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    srand(time(nullptr));

    int n;
    cout << "Введите количество элементов массива: ";
    cin >> n;

    // Генерация случайных чисел
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100000; // Случайные числа от 0 до 99999
    }

    // Замер времени выполнения
    auto start = chrono::high_resolution_clock::now();
    radixSort(arr);
    auto end = chrono::high_resolution_clock::now();

    chrono::duration<double> duration = end - start;
    cout << "Время выполнения (поразрядная сортировка): "
        << duration.count() << " секунд" << endl;

    return 0;
}
