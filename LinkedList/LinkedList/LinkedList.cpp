#include <iostream>
using namespace std;

class Node {
public: 
	int Value; //Хранимые данные
	Node* Next; //Адрес на следующий узел. Тк указатель должен указывать на тип Node, пишем Node* Next.
};

void showList(Node* _head) {
	//Цикл while. Пока указатель на головной элемеент не равен NULL, выводим значение.
	while (_head != NULL) {
		cout << _head->Value << endl;
		_head = _head->Next;
	}
}

void insertAtFront(Node** _listHead, int _value) {
	//1. Создать узел
	Node* newNode = new Node;
	newNode->Value = _value;
	//2. Сделать новый узел головным
	newNode->Next = *_listHead;
	//3. Переназначить указатель Head на новый головной узел
	*_listHead = newNode;

}

void insertAtEnd(Node** _listHead, int _value) {
	//1. Подготовить узел
	Node* newNode = new Node;
	newNode->Value = _value;
	newNode->Next = NULL;
	//2. Подставить узел после последнего
	// Нужно учитывать пуст ли список
	// Также указать на NULL в последнем узле
}

int main() 
	{
	Node* Head = new Node;
	Head->Value = 0;
	Head->Next = NULL;
	//insertAtFront(&Head, 1);
	//insertAtFront(&Head, 2);
	//insertAtFront(&Head, 3);
	//showList(Head);
}
