#include <iostream>
#include <string>
using namespace std;

int stringToASCII(string str) {
	int codeASCII = 0;
	for (int i = 0; i < str.length(); i++) {
		codeASCII += int(str[i]);
	}
	return codeASCII;
}

int main() {
	string carecter = "w";
	while (carecter != "q") {
		cin >> carecter;
		cout << stringToASCII(carecter) << endl;
	}
}