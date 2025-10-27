#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

// Структура для хранения предмета
struct Item {
    int weight;
    int value;
    double ratio; // ценность / вес для жадного алгоритма

    Item(int w, int v) : weight(w), value(v), ratio((double)v / w) {}
};

// === 1. Метод динамического программирования (Беллмана) ===
int knapsackDP(const vector<Item>& items, int W) {
    int n = items.size();
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    for (int i = 1; i <= n; ++i) {
        for (int w = 0; w <= W; ++w) {
            if (items[i - 1].weight <= w)
                dp[i][w] = max(dp[i - 1][w], dp[i - 1][w - items[i - 1].weight] + items[i - 1].value);
            else
                dp[i][w] = dp[i - 1][w];
        }
    }

    return dp[n][W];
}

// === 2. Жадный алгоритм (по удельной ценности) ===
int knapsackGreedy(vector<Item> items, int W) {
    sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
        return a.ratio > b.ratio;
        });

    int totalValue = 0, remaining = W;

    for (const auto& item : items) {
        if (item.weight <= remaining) {
            totalValue += item.value;
            remaining -= item.weight;
        }
    }

    return totalValue;
}

// === 3. Полный перебор (brute-force) ===
int knapsackBruteForce(const vector<Item>& items, int index, int remainingWeight) {
    if (index == 0 || remainingWeight == 0)
        return 0;

    const Item& current = items[index - 1];

    if (current.weight > remainingWeight)
        return knapsackBruteForce(items, index - 1, remainingWeight);

    return max(
        knapsackBruteForce(items, index - 1, remainingWeight),
        current.value + knapsackBruteForce(items, index - 1, remainingWeight - current.weight)
    );
}

// === Основная программа ===
int main() {
    setlocale(LC_ALL, "Russian");

    int k, W;

    cout << "Введите количество предметов (k): ";
    cin >> k;

    cout << "Введите вместимость рюкзака (W): ";
    cin >> W;

    vector<Item> items;

    for (int i = 0; i < k; ++i) {
        int weight, value;
        cout << "Введите вес и ценность предмета " << i + 1 << ": ";
        cin >> weight >> value;
        items.emplace_back(weight, value);
    }

    cout << "\nРешение методом динамического программирования (Беллмана):\n";
    cout << knapsackDP(items, W) << endl;

    cout << "\nРешение жадным алгоритмом:\n";
    cout << knapsackGreedy(items, W) << endl;

    cout << "\nРешение методом полного перебора:\n";
    cout << knapsackBruteForce(items, items.size(), W) << endl;

    return 0;
}