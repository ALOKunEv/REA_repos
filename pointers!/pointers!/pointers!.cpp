//#include <iostream>
//using namespace std;
//
//
//
//void main() {
//	int size;
//	cout << "Enter size of the array: " << endl;
//	cin >> size;
//	int* array = new int[size];
//	for (int i = 0; i < size; i++) {
//		cout << "array[" << i << "]" << endl;
//		cin >> *(array + i);
//	}
//
//	for (int i = 0; i < size; i++) {
//		cout << *(array + i) << endl;
//	}
//
//}
/*
#include <iostream>


using namespace std;
int main() {
	int size;
	cin >> size;
	int* array = new int[size];
	for (int i = 0; i < size; i++) {
		cin >> *(array + i);
	}
	for (int i = 0; i < size; i++) {
		cout << *(array + i) << " ";
	}

	cout << endl << *array << endl;
	delete[]array;
	cout << *array << endl;
	array = NULL;
	cout << *array << endl;

	return 0;
} */

#include <iostream>


using namespace std;
int main() {
	int n = 5; 
	int* pn = &n;
	cout << pn << endl;
	cout << *pn << endl;
	cout << &pn << endl;
}