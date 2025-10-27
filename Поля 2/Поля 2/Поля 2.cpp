#include <iostream>
#include <vector>
#include <typeinfo>
using namespace std;

// Базовый класс с виртуальным методом show
class Base {
public:
    virtual void show() const = 0; // Чисто виртуальная функция
    virtual ~Base() = default;
};

// Шаблонный класс Point2D для хранения координат x и y
template <typename T>
class Point2D {
protected:
    T x, y;

public:
    Point2D(T x, T y) : x(x), y(y) {}
    virtual void show() const {
        cout << "x: " << x << ", y: " << y;
    }
};

// Шаблонный класс Z для хранения координаты z
template <typename T>
class Z {
protected:
    T z;

public:
    Z(T z) : z(z) {}
    virtual void show() const {
        cout << ", z: " << z;
    }
};

// Шаблонный класс H для хранения однородной координаты h
template <typename T>
class H {
protected:
    T h;

public:
    H(T h) {
        if (h == 0) {
            throw invalid_argument("Однородная координата h не может быть равна 0.");
        }
        this->h = h;
    }
    virtual void show() const {
        cout << ", h: " << h;
    }
};

// Шаблонный класс Point3Dh, наследующий Point2D, Z, H и Base
template <typename T>
class Point3Dh : public Point2D<T>, public Z<T>, public H<T>, public Base {
public:
    // Конструктор для задания всех координат
    Point3Dh(T x, T y, T z, T h) : Point2D<T>(x, y), Z<T>(z), H<T>(h) {}

    // Реализация виртуального метода show
    void show() const override {
        cout << "Реальные координаты: x: " << this->x / this->h
            << ", y: " << this->y / this->h
            << ", z: " << this->z / this->h << endl;
        cout << "Однородные координаты: ";
        Point2D<T>::show();
        Z<T>::show();
        H<T>::show();
        cout << endl;
    }
};

// Функция для ввода объекта с клавиатуры
template <typename T>
Point3Dh<T>* createPointFromInput() {
    T x, y, z, h;
    cout << "Введите координату x: ";
    cin >> x;
    cout << "Введите координату y: ";
    cin >> y;
    cout << "Введите координату z: ";
    cin >> z;
    cout << "Введите однородную координату h (h != 0): ";
    cin >> h;

    try {
        return new Point3Dh<T>(x, y, z, h);
    }
    catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
        return nullptr;
    }
}

int main() {
    // Устанавливаем локаль для работы с русским языком
    setlocale(LC_ALL, "Russian");

    vector<Base*> points; // Вектор для хранения указателей на базовый класс
    int choice;

    try {
        cout << "Добавить точку вручную или использовать предопределенные значения?" << endl;
        cout << "1. Ввести вручную" << endl;
        cout << "2. Использовать предопределенные значения" << endl;
        cout << "Ваш выбор: ";
        cin >> choice;

        if (choice == 1) {
            int numPoints;
            cout << "Сколько точек вы хотите ввести? ";
            cin >> numPoints;

            for (int i = 0; i < numPoints; ++i) {
                cout << "Ввод данных для точки " << i + 1 << ":" << endl;
                int typeChoice;
                cout << "Выберите тип данных (1 - int, 2 - short, 3 - double, 4 - float, 5 - long): ";
                cin >> typeChoice;

                switch (typeChoice) {
                case 1: {
                    auto point = createPointFromInput<int>();
                    if (point) points.push_back(point);
                    break;
                }
                case 2: {
                    auto point = createPointFromInput<short>();
                    if (point) points.push_back(point);
                    break;
                }
                case 3: {
                    auto point = createPointFromInput<double>();
                    if (point) points.push_back(point);
                    break;
                }
                case 4: {
                    auto point = createPointFromInput<float>();
                    if (point) points.push_back(point);
                    break;
                }
                case 5: {
                    auto point = createPointFromInput<long>();
                    if (point) points.push_back(point);
                    break;
                }
                default:
                    cout << "Неверный выбор типа данных!" << endl;
                    break;
                }
            }
        }
        else {
            // Используем предопределенные значения
            points.push_back(new Point3Dh<int>(1, 2, 3, 1));
            points.push_back(new Point3Dh<short>(4, 5, 6, 2));
            points.push_back(new Point3Dh<double>(1.1, 2.2, 3.3, 1.0));
            points.push_back(new Point3Dh<float>(7.7, 8.8, 9.9, 2.2));
            points.push_back(new Point3Dh<long>(1000, 2000, 3000, 100));
        }

        // Вывод информации о всех точках
        cout << "Информация о точках:" << endl;
        for (size_t i = 0; i < points.size(); ++i) {
            cout << "Точка " << i + 1 << ": ";
            points[i]->show();
            cout << endl;
        }

        // Очистка вектора и освобождение памяти
        for (auto point : points) {
            delete point;
        }
        points.clear();

    }
    catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }

    return 0;
}