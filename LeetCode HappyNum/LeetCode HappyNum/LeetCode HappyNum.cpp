#include <iostream>
using namespace std;

bool isHappy(int n) {
    while (n != 1 and n != 0) {

        if (n < 10) {
            n = n * n;
        }
        else if (n < 100) {
            int n1, n2;
            n1 = n % 10;
            n = n / 10;
            n2 = n;
            n = n1 * n1 + n2 * n2;
        }
        else if (n < 1000) {
            int n1, n2, n3;
            n1 = n % 10;
            n = n / 10;
            n2 = n % 10;
            n = n / 10;
            n3 = n;
            n = n1 * n1 + n2 * n2 + n3 * n3;
        }

        if (n == 1) {
            return true;
        }
        else if (n == 0){
            return false;
        }
    }
}


int main()
{
    cout << isHappy(19)<< endl;
}