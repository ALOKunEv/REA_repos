#include <iostream>
#include <string>//..... со строками
#include <windows.h>//нужен для функций работы с консолью
#include <ctime>// модуль для работы с временем


using namespace std;

//наша структура
struct Node {
    long int fkey;//уникальный ключ, будет равен текущему времени в секундах
    string lastName;
    Node* next; //указатель на следующий элемент
    Node* prev; //указатель на предыдущий элемент
};

Node* tail = nullptr; //глобальный указатель, что список пуст. tail будет указывать на последний элемент в списке


//будет возвращать булево значение, указывающее на пустоту списка.
bool isEmpty() {
    return tail == nullptr;
}

//Подсчет количества элементов списка
int countElements() {
    if (isEmpty()) {
        return 0;
    }

    int count = 0;
    Node* current = tail; //устанавливается указатель current на последний элемент списка (tail)
    do {
        count++;
        current = current->next;
    } while (current != tail);

    return count;
}

//Вывод на экран содержимого списка
void display() {
    if (isEmpty()) {
        cout << "Список пуст\n";
        return;
    }

    int count = countElements();

    // Вывод заголовка таблицы
    cout << "Список\n";
    cout << "N п/п\tКлюч\t\tФамилия\n";

    // Вывод элементов списка с их информацией из хвоста в начало
    Node* current = tail->next;
    int counter = 1;
    do {
        cout << counter++ << "\t" << current->fkey << "\t" << current->lastName << "\n";
        current = current->next;
    } while (current != tail->next);
    cout << "Всего в списке " << count << " элементов.\n";
}

//поменять местами i-й и j-й элементы списка
void swapNodes(int i, int j) {
    if (isEmpty() || i <= 0 || j <= 0 || countElements() < max(i, j)) {
        cout << "Некорректные индексы i или j\n";
        return;
    }

    Node* nodeI = tail->next;
    Node* nodeJ = tail->next;

    // Находим i-ый элемент
    for (int k = 1; k < i; ++k) {
        nodeI = nodeI->next;
    }

    // Находим j-ый элемент
    for (int k = 1; k < j; ++k) {
        nodeJ = nodeJ->next;
    }

    // Меняем местами данные в i-ом и j-ом элементах
    Node temp = *nodeI;//создали узел посредник для обмена со значениями i-го узла струткуры
    nodeI->fkey = nodeJ->fkey;
    nodeI->lastName = nodeJ->lastName;
    nodeJ->fkey = temp.fkey;
    nodeJ->lastName = temp.lastName;
    cout << "Элементы списка " << i << "-й и " << j << "-й поменяны местами." << endl;
}

// функция для исключения элемента перед элементом с заданным ключом
void delitekey(Node* current, long int key) {
    // Проверяем список (пустой или состоит из одного элемента)
    if (current == nullptr || current->next == nullptr) {
        cout << "Список пустой или состоит из одного элемента " << endl;
        return;
    }
    else {
        // проходим по списку
        while (current->next != nullptr) {
            //находим элемент с заданным ключом, направляем указатель на предыдущий
            if (current->next->fkey == key) {
                Node* temp = current;
                current = current->next;
                current->prev = temp->prev; // тут перенаправляем
                temp->prev->next = current;
                // удаляем элемент
                delete temp;
                return;
            }
            current = current->next;
        }
        // если нет такого ключа 
        cout << "Данный ключ не найден " << endl;
    }
}


// функция для исключения элемента перед i-ым по номеру элементом
void deletenumber(int i) {
    if (isEmpty() || i <= 1 || i > countElements()) {
        cout << "Некорректный индекс для удаления элемента." << endl;
        return;
    }

    Node* current = tail->next;
    Node* prev = tail;
    int currentIndex = 1;

    while (currentIndex != i - 1) {
        prev = current; //сохраняем указатель на предыдущий элемент.
        current = current->next;
        currentIndex++;
    }

    prev->next = current->next; //пропускаем текущий элемент в списке в процессе его удаления

    delete current; // освобождаем память

    cout << "Элемент перед элементом с номером " << i << " удален." << endl;
}


//вставка нового узла в начало списка.
void insertFront(int fkey, const string& lastName) {
    Node* newNode = new Node;
    newNode->fkey = fkey;
    newNode->lastName = lastName;

    if (isEmpty()) {
        tail = newNode;
        tail->next = tail;
        tail->prev = tail;
    }
    else {
        newNode->next = tail->next;
        newNode->prev = tail;
        tail->next->prev = newNode;
        tail->next = newNode;
    }
}

//вставка нового узла в конец списка.
void insertBack(int fkey, const string& lastName) {
    Node* newNode = new Node;
    newNode->fkey = fkey;
    newNode->lastName = lastName;

    if (isEmpty()) {
        tail = newNode;
        tail->next = tail;
        tail->prev = tail;
    }
    else {
        newNode->next = tail->next;
        newNode->prev = tail;
        tail->next->prev = newNode;
        tail->next = newNode;
        tail = newNode; //обновили указатель на хвост списка
    }
}

//удаление списка и очистка памяти
void clear_spisok() {
    if (isEmpty()) {
        return;
    }

    Node* current = tail->next;
    while (current != tail) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    delete tail;
    tail = nullptr;
}

//Исключение элемента из начала списка
void removeFront() {
    if (isEmpty()) {
        return;
    }

    Node* toDelete = tail->next;
    if (tail->next == tail) {
        delete toDelete;
        tail = nullptr;
    }
    else {
        tail->next = toDelete->next;
        toDelete->next->prev = tail;
        delete toDelete;
    }
}

//Исключение элемента из конца списка
void removeBack() {
    if (isEmpty()) {
        return;
    }

    Node* toDelete = tail;
    if (tail->next == tail) {
        delete toDelete;
        tail = nullptr;
    }
    else {
        tail = tail->prev;
        tail->next = toDelete->next;
        toDelete->next->prev = tail;
        delete toDelete;
    }
}



int main() {
    setlocale(LC_ALL, "ru");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int choice = 0;
    int ii = 0, jj = 0;
    long int fkey;
    string lastName;

    do {
        system("cls");  // очищаем экран
        cout << "Выберите действие:\n";
        cout << "1. Создание пустого списка.\n";
        cout << "2. Подсчет количества элементов списка.\n";
        cout << "3. Вывод на экран содержимого списка.\n";
        cout << "4. Вставка элемента в начало списка.\n";
        cout << "5. Вставка элемента в конец списка.\n";
        cout << "6. Исключение элемента из начала списка.\n";
        cout << "7. Исключение элемента из конца списка.\n";
        cout << "8. Юдина: Поменять местами i-ый и j-ый по номерам элементы.\n";
        cout << "9. Звягинцева: Исключить элемент перед элементом с заданным ключом.\n";
        cout << "10. Ермакова: Исключить элемент перед i-ым по номеру элементом\n";
        cout << "11. Уничтожение списка с освобождением памяти.\n";
        cout << "12. Выход.\n\n\n";
        cout << "" << endl;
        cout << "Введите номер пункта (целое число)>" << endl;
        cin >> choice;

        switch (choice) {
        case 1: {
            if (isEmpty()) {
                cout << "" << endl;
                cout << "Список создан...\n";
            }
            cout << "" << endl;
            system("pause");//тут программа ждет от нас "нажатия любой клавиши", чтобы пользователь мог увидеть результат выполнения выбранного пункта
            break;
        }
        case 2: {
            cout << "" << endl;
            cout << "Количество элементов в списке = " << countElements() << "\n";
            cout << "" << endl;
            system("pause");
            break;
        }
        case 3: {
            cout << "" << endl;
            display();
            cout << "" << endl;
            system("pause");
            break;
        }
        case 4: {
            fkey = time(NULL); // получить текущую дату, выраженную в секундах в качестве ключа
            cout << "" << endl;
            cout << "Введите фамилию: ";
            cin >> lastName;
            insertFront(fkey, lastName);
            cout << "Эдемент добавлен в начало списка." << endl;
            system("pause");
            break;
        }
        case 5: {
            fkey = time(NULL);
            cout << "" << endl;
            cout << "Введите фамилию: ";
            cin >> lastName;
            insertBack(fkey, lastName);
            cout << "Эдемент добавлен в конец списка." << endl;
            system("pause");
            break;
        }
        case 6: {
            removeFront();
            cout << "" << endl;
            cout << "Эдемент исключен из начала списка." << endl;
            system("pause");
            break;
        }
        case 7: {
            removeBack();
            cout << "" << endl;
            cout << "Эдемент исключен из конца списка." << endl;
            system("pause");
            break;
        }
        case 8: {
            cout << "" << endl;
            cout << "Введите номер i (начиная с 1-цы): ";
            cin >> ii;
            cout << "Введите номер j: ";
            cin >> jj;
            swapNodes(ii, jj);
            system("pause");
            break;
        }
        case 9: {
            cout << endl;
            long int key;
            cout << "Введите номер ключа: ";
            cin >> key;
            delitekey(tail, key);
            system("pause");
            break;
        }
        case 10: {
            cout << endl;
            cout << "Введите номер элемента(начиная с номера 2): ";
            cin >> ii;
            deletenumber(ii);
            system("pause");
            break;
        }
        case 11: {
            clear_spisok();//наша функция очистки списка
            cout << "" << endl;
            cout << " Список очищен...\n";
            system("pause");
            break;
        }
        case 12: {
            cout << " До новых встреч...\n";
            system("pause");
        }
        default:
        { cout << "Неверный выбор, до свидания))\n"; exit(0); }
        }
    } while (choice != 13);

    return 0;
}