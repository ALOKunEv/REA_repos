#include <iostream>
#include <locale>
using namespace std;

// Класс для хранения координат на плоскости (x, y)
class Point2D {
protected:
    int x, y;

public:
    Point2D(int xCoord, int yCoord) : x(xCoord), y(yCoord) {}
    virtual void print() const {
        cout << "x: " << x << ", y: " << y;
    }
};

// Класс для хранения координаты z
class Z {
protected:
    int z;

public:
    Z(int zCoord) : z(zCoord) {}
    virtual void print() const {
        cout << ", z: " << z;
    }
};

// Класс для хранения однородной координаты h
class H {
protected:
    double h;

public:
    H(double hCoord) {
        if (hCoord == 0.0) {
            throw invalid_argument("Однородная координата h не может быть равна 0.");
        }
        h = hCoord;
    }
    virtual void print() const {
        cout << ", h: " << h;
    }
};

// Класс для трехмерной точки в однородных координатах
class Point3Dh : public Point2D, public Z, public H {
public:
    Point3Dh(int xCoord, int yCoord, int zCoord, double hCoord)
        : Point2D(xCoord, yCoord), Z(zCoord), H(hCoord) {}

    void print() const override {
        cout << "Точка в однородных координатах: " << endl;
        cout << "Реальные координаты: ";
        cout << "x: " << x / h << ", y: " << y / h << ", z: " << z / h << endl;
        cout << "Однородные координаты: ";
        Point2D::print();
        Z::print();
        H::print();
        cout << endl;
    }
};

// Тестирование программы
int main() {
    setlocale(LC_ALL, "Russian");

    try {
        int n;
        cout << "Введите количество точек: ";
        cin >> n;

        for (int i = 0; i < n; i++) {
            cout << "\nВведите координаты для точки " << i + 1 << ":" << endl;
            int x, y, z;
            double h;

            cout << "Введите x: ";
            cin >> x;
            cout << "Введите y: ";
            cin >> y;
            cout << "Введите z: ";
            cin >> z;
            cout << "Введите h (не равное 0): ";
            cin >> h;

            // Создаем объект точки
            Point3Dh point(x, y, z, h);

            // Выводим информацию о точке
            cout << "\nИнформация о точке " << i + 1 << ":" << endl;
            point.print();
        }
    }
    catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }

    return 0;
}       