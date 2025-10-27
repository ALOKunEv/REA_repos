#include <vector>
#include <climits>
using namespace std;

class Solution {
public:
    vector<int> closestPrimes(int left, int right) {
        vector<bool> is_prime(right + 1, true);
        is_prime[0] = is_prime[1] = false;

        // Решето Эратосфена
        for (int i = 2; i * i <= right; ++i) {
            if (is_prime[i]) {
                for (int j = i * i; j <= right; j += i) {
                    is_prime[j] = false;
                }
            }
        }

        // Собираем простые в диапазоне [left, right]
        vector<int> primes;
        for (int i = left; i <= right; ++i) {
            if (is_prime[i]) {
                primes.push_back(i);
            }
        }

        // Проверяем, есть ли хотя бы два простых числа
        if (primes.size() < 2) {
            return {-1, -1};
        }

        // Ищем пару с минимальной разницей
        vector<int> result = {primes[0], primes[1]};
        int min_gap = primes[1] - primes[0];

        for (int i = 1; i < primes.size() - 1; ++i) {
            int current_gap = primes[i + 1] - primes[i];
            if (current_gap < min_gap) {
                min_gap = current_gap;
                result = {primes[i], primes[i + 1]};
            }
        }

        return result;
    }
};