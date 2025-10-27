#include <iostream>
#include <string>
#include <vector>
	
using namespace std;

struct reader
{

};

class book {
	string title;
	vector<string> authors;
	unsigned int year;
	string publisher;
	unsigned int pages;
public:
	book(string _title, vector<string> _authors, unsigned int _year, string _publisher, unsigned int _pages) {
		title = _title;
		authors = _authors;
		year = _year;
		publisher = _publisher;
		pages = _pages;
	}
};

class	cathalog_book : book {
	unsigned int ID;
	unsigned int quantity;
	unsigned int instances;
public:
	cathalog_book(string _title, vector<string> _authors, unsigned int _year, string _publisher, unsigned int _pages, unsigned int _ID, unsigned int _quantity, unsigned int _instances) 
		: book(_title, _authors, _year, _publisher, _pages), ID(_ID), quantity(_quantity), instances(_instances) {}
};
int main() {
	//vector<int> v(3, 5);
	//v.push_back(6);
	//for (int n : v) {
	//	cout << n << " ";
	//}
	return 0;
}