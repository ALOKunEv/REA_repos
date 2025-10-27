#include <iostream>


using namespace std;

class Number {
	int value;
public:
	Number(int _value) : value(_value) {}
	int getValue() {
		return value;
	}
	Number operator +(Number& num) {
		return value + num.getValue();
	}
};

int main() {
	Number n1(5), n2(10);
	Number n3(n1 + n2);
	cout << n3.getValue() << endl;

	cout << n3.getValue() << endl;
	return 0;
}