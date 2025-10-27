#include <iostream>
using namespace std;

class Node {
public:
	int value;
	Node* next;
};

class LinkedList {
private:
	Node* Head;

public:
	//Конструктор
	LinkedList(int _value) {
		Head = new Node; 
		Head->value = _value;
		Head->next = NULL;
	}

	// Добавть: в начало; в конец; после i-го;
	void insertAtFront(int _value) {
		//1. Создать узел.
		Node* newNode = new Node;
		newNode->value = _value;
		newNode->next = Head;
		//2. Указатель Head должен указывать на новый элемент
		Head = newNode;
	}

	void insertAtEnd(int _value) {
		//1. Создать узел.
		Node* newNode = new Node;
		newNode->value = _value;
		newNode->next = NULL;

		//2. Вставить его в конец.
			//2.1 Дойти до конца списка
		Node* _Head = Head;
		while (_Head->next != NULL) {
			_Head = _Head->next;
		}
			//2.2 Вставить в конец
		_Head->next = newNode;
	}

	void insertAfter(int index, int _value) {
		// 1. Создать узел
		Node* newNode = new Node;
		newNode->value = _value;

		// 2. Добраться до узла, после которого нужно вставить
		Node* _Head = Head;
		for (int i = 0; i < index; i++) {

		}
		// 3. Указатель нового узла должен указывать на узел, следующий после того узла, посл которого мы вставляем,
		//    а его указатель должен указывать на новый.
		newNode->next = _Head->next;
		_Head->next = newNode;
	}

	// Удалить: в начале; в конеце; после i-го;
	
	// Вывести
	void showList() {
		//Цикл while. Пока указатель на головной элемеент не равен NULL, выводим значение.
		Node* _Head = Head; //Возможно костыль. если бы в цикле был оригинальный указатель, то при каждом последующем выводе почему-то было бы меньше элементов. с конца
		while (_Head != NULL) {
			cout << _Head->value << endl;
			_Head = _Head->next;
		}
	} 
};


int main() {
	LinkedList t(1);
	t.showList();
	cout << "-------------" << endl;
	t.insertAtFront(2);
	t.insertAtFront(3);
	t.showList();
	t.insertAtEnd(0);
	t.showList();
	cout << "-------------" << endl;
	t.insertAfter(2, 55);
	t.showList();
}