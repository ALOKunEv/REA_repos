#include <iostream>
#include <string>

using namespace std;


class Employee {
	static int i;

	int age = 0;
	double exp = 0;
	string name = "None";
	string position = "None";
	char gender = '-';
	double salary = 0;
	string organization = "None";
public:
	Employee() { // конструктор
		i++; // увеличиваем количество созданных объектов
	}
	Employee(string Name, int Age, char Gender) {
		i++;
		name = Name;
		age = Age;
		gender = Gender;
	}
	~Employee() { // деструктор
		i--; // уменьшаем количество созданных объектов
	}

	static void showCount()
	{
		cout << "Count: " << i << endl;
	}

	// Все сеттеры
	void setName(string Name) { name = Name; }
	void setAge(int Age) { age = Age; }
	void setGender(char Gender) { gender = Gender; }
	void setSalary(double Salary) { salary = Salary; }
	void setPosition(string Position) { position = Position; }
	void setOrganization(string Organization) { organization = Organization; }
	void setExp(double Exp) { exp = Exp; }

	//Действия над объектами класса
	void getInfo() const {
		cout << "Организация - " << organization << endl;
		cout << "Должность - " << position << endl;
		cout << "Опыт работы - " << exp << " лет" << endl;
		cout << "Зарплата - " << salary << " $" << endl;

	}

	void changePosition(string NewPosition) {
		setPosition(NewPosition);
	}

	void calculateSalary(double NewSalary) {
		setSalary(NewSalary);
	}

	void getPersonalInfo() const {
		cout << "Имя - " << name << endl;
		cout << "Возраст - " << age << endl;
		cout << "Пол - " << gender << endl;
	}
};
// инициализация статического члена класса
// (обязательно вне класса!!! Так как под него не выделена память!)
int Employee::i = 0;

int ChooseCharacter(int _size) {
	int _choice;
	do {
		cout << "Выберите сотрудника(от 1 до " << _size << "): ";
		cin >> _choice;
		cout << endl;

		if ((_choice < 1) || (_choice > _size)) cout << "Некорректно введен номер сотрудника..." << endl;
	} while ((_choice < 1) || (_choice > _size));
	return _choice - 1;
}

int main() {
	setlocale(LC_ALL, "Russian");
	int size; 
	cout << endl;

	//юзер выбирает сколько в массиве работников
	do {
		cout << "Введите кол-во сотрудников (от 2 до 5): ";
		cin >> size;
		cout << endl; 
		if (size < 2 || size > 5) cout << "Это не число от 2 до 5..." << endl;
	} while (size < 2 || size > 5);

	Employee** array = new Employee*[size];

	//вводим первоначальные данные о сотруднике
	for (int i = 0; i < size; i++) {
		string _newName;
		char _newGender;
		int _newAge;
		do {
			cout << "Введите имя: ";
			cin >> _newName;
			cout << endl;
			cout << "Введите возраст: ";
			cin >> _newAge;
			cout << endl;
			cout << "Введите пол (m/w): ";
			cin >> _newGender;
			cout << endl;

			if (_newAge < 18) cout << "Слишком мало лет..." << endl;
			if ((_newGender != 'w') && (_newGender != 'm')) cout << "Некоректно введен пол" << endl;

		} while ( _newAge < 18 || (_newGender != 'w' && _newGender != 'm'));
		array[i] = new Employee(_newName, _newAge, _newGender);
	}

	
	int choice; 
	int choice1;
	int choice2;
	//реализуем меню
	do {
		cout << "Выберите вариант действия: " << endl;
		cout << "1 - Вывести Имя, возраст и пол сотрудника" << endl;
		cout << "2 - Вывести организацию, должность, заработную плату и опыт" << endl;
		cout << "3 - Изменить имя, возраст и пол сотрудника" << endl;
		cout << "4 - Изменить организацию, должность, заработную плату и опыт" << endl;
		cout << "5 - Вывести кол-во сотрудников" << endl;
		cout << "6 - Вывести всех сотрудников" << endl;
		cout << "0 - Выход" << endl;
		
		//объявляем переменные до switch case 
		cin >> choice; 
		string _org;
		string _pos;
		int _empChoice;

		switch (choice) {
		case 1:
			_empChoice = ChooseCharacter(size);
			array[_empChoice]->getPersonalInfo();
			break;
		case 2:
			_empChoice = ChooseCharacter(size);
			array[_empChoice]->getInfo();
			break;
		case 3:


			do {
				_empChoice = ChooseCharacter(size);
				cout << "3.1 - Изменить имя" << endl;
				cout << "3.2 - Изменить возраст" << endl;
				cout << "3.3 - Изменить пол" << endl;
				cin >> choice1;
				string _newName;
				switch (choice1) {
				case 1: 
					
					cout << "Введите имя: ";
					cin >> _newName;
					cout << endl;
					array[_empChoice]->setName(_newName);
					break;
				case 2: 
					int _newAge;
					cout << "Введите возраст: ";
					cin >> _newAge;
					cout << endl;
					array[_empChoice]->setAge(_newAge);
					break;
				case 3: 
					char _newGen;
					cout << "Введите пол: ";
					cin >> _newGen;
					cout << endl;
					array[_empChoice]->setGender(_newGen);
					break;
				}
			} while (choice1 != 1 && choice1 != 2 && choice1 != 3);    // если не работает ||, то попробовать &&
			break;
		case 4:

			do {
				_empChoice = ChooseCharacter(size);
				cout << "4.1 - Изменить организацию" << endl;
				cout << "4.2 - Изменить должность" << endl;
				cout << "4.3 - Изменить опыт" << endl;
				cout << "4.4 - Изменить зп" << endl;
				cin >> choice2;

				switch (choice2) {
				case 1:
					cout << "Введите организацию: ";
					cin >> _org;
					cout << endl;
					array[_empChoice]->setOrganization(_org);
					break;
				case 2:
					
					cout << "Введите должность: ";
					cin >> _pos;
					cout << endl;
					array[_empChoice]->setPosition(_pos);
					break;
				case 3:
					double _exp;
					cout << "Введите опыт: ";
					cin >> _exp;
					cout << endl;
					array[_empChoice]->setExp(_exp);
					break;
				case 4: 
					double _sal;
					cout << "Введите зп: ";
					cin >> _sal;
					cout << endl;
					array[_empChoice]->setSalary(_sal);
					break;
				}
				break;
		case 5: Employee::showCount();
			break;
		case 6: for (int i = 0; i < size; i++) {
			array[i]->getPersonalInfo();
			cout << endl;
		}
			break;
			} while (choice2 != 0);

		};
	} while (choice !=0);


	
		//Освобождение памяти
		for (int i = 0; i < size; i++) {
			delete array[i];
		}
		delete[] array;
	
	return 0;
}