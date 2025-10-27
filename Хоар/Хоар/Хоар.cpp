#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>

using namespace std;

// Функция для разделения массива
int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high]; // Опорный элемент
    int i = low - 1;

    for (int j = low; j < high; ++j) {
        if (arr[j] <= pivot) {
            ++i;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

// Быстрая сортировка
void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    // Ввод количества элементов
    int n;
    cout << "Введите количество элементов массива: ";
    cin >> n;

    vector<int> arr(n);

    // Генерация случайного массива
    cout << "Изначальный массив: ";
    srand(time(0));
    for (int i = 0; i < n; ++i) {
        arr[i] = rand() % 100; // Элементы от 0 до 99
        cout << arr[i] << " ";
    }
    cout << endl;

    // Засекаем время выполнения
    auto start = chrono::high_resolution_clock::now();

    quickSort(arr, 0, n - 1);

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed = end - start;

    // Вывод отсортированного массива
    cout << "Отсортированный массив: ";
    for (const int& num : arr) {
        cout << num << " ";
    }
    cout << endl;

    // Вывод времени выполнения
    cout << "Время выполнения: " << elapsed.count() << " секунд" << endl;

    return 0;
}
