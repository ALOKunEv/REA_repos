//#include <iostream>
//using namespace std;
//
//
//struct Node {
//	int data;
//	Node* left;
//	Node* right;
//	Node(int value) {
//		data = value;
//		left = nullptr;
//		right = nullptr;
//	}
//}; 
//Node* insert(Node* node, int data) {
//}
#include <iostream>
using namespace std;


struct Node {
	int data; 
	Node* next;
	Node(int value) : data(value), next(nullptr) {}
};

Node* insert(Node* node, int key) {
	node->data = key;
	node->next = nullptr;
}

Node* show() {
	
}