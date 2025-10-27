#pragma once
#include <conio.h>
#include <windows.h>
#include <vector>
#include <iostream>
using namespace std;
// Базовый класс для фигур
class shape {
public:
    virtual void show(HDC hdc) = 0; // Чисто виртуальный метод для отображения фигуры
    virtual ~shape() {} // Виртуальный деструктор
};
// Класс точка
class point : shape {
public:
    int x, y;
    COLORREF color;
    point(int x, int y, COLORREF c = RGB(255, 255, 255)) : x(x), y(y), color(c) {}
    void show(HDC hdc)
    {
        SetPixel(hdc, x, y, color);
    }
};
// Класс прямоугольник
class rectangle : shape {
    point top_left;
    point bottom_right;
    COLORREF color;
    COLORREF background_color;
    bool filled;
public:
    rectangle(int x1, int y1, int x2, int y2, COLORREF c, bool filled = false, COLORREF bc = RGB(255, 255, 255)) : top_left(x1, y1), bottom_right(x2, y2), color(c), background_color(bc), filled(filled) {}
    void show(HDC hdc) {
        SelectObject(hdc, GetStockObject(DC_PEN));
        SetDCPenColor(hdc, color);
        SetDCBrushColor(hdc, background_color);
        if (filled) {
            SelectObject(hdc, GetStockObject(DC_BRUSH));
        }
        else {
            SelectObject(hdc, GetStockObject(NULL_BRUSH));
        }
        Rectangle(hdc, top_left.x, top_left.y, bottom_right.x, bottom_right.y); //Rectangle - функция прямоугольника
    }
};
// Класс линия
class line : public shape {
    point start;
    point end;
    COLORREF color;

public:
    line(int x1, int y1, int x2, int y2, COLORREF c) : start(x1, y1), end(x2, y2), color(c) {}
    void show(HDC hdc) override {
        SelectObject(hdc, GetStockObject(DC_PEN));
        SetDCPenColor(hdc, color);
        MoveToEx(hdc, start.x, start.y, NULL);
        LineTo(hdc, end.x, end.y); //LineTo - функция линии
    }
};
// Класс эллипс
class ellipse : shape {
    point top_left;
    point bottom_right;
    COLORREF color;
    COLORREF background_color;
    bool filled;
public:
    ellipse(int x1, int y1, int x2, int y2, COLORREF c, bool filled = false, COLORREF bc = RGB(255, 255, 255)) : top_left(x1, y1), bottom_right(x2, y2), color(c), background_color(bc), filled(filled) {}
    void show(HDC hdc) {
        SelectObject(hdc, GetStockObject(DC_PEN));
        SetDCPenColor(hdc, color);
        SetDCBrushColor(hdc, background_color);
        if (filled) {
            SelectObject(hdc, GetStockObject(DC_BRUSH));
        }
        else {
            SelectObject(hdc, GetStockObject(NULL_BRUSH));
        }
        Ellipse(hdc, top_left.x, top_left.y, bottom_right.x, bottom_right.y); //Ellipse - функция эллипса
    }
};
// Класс многоугольник 
class polygon : shape {
    POINT* lppt; // указатель на массив структур point, Параметр lppt указывает на массив структур point, в котором должны находится координаты вершин многоугольника.
    COLORREF color;
    COLORREF background_color;
    bool filled;
public:
    polygon(const POINT top[], COLORREF c, bool filled = false, COLORREF bc = RGB(255, 255, 255)) : color(bc), background_color(bc), filled(filled) {
        lppt = new POINT[6];
        for (int i = 0; i < 6; i++) {
            lppt[i] = top[i];
        }
    }
    void show(HDC hdc) {
        SelectObject(hdc, GetStockObject(DC_PEN));
        SetDCPenColor(hdc, color);
        if (filled) {
            SelectObject(hdc, GetStockObject(DC_BRUSH));
            SetDCBrushColor(hdc, color);
        }
        else {
            SelectObject(hdc, GetStockObject(NULL_BRUSH));
        }
        Polygon(hdc, lppt, 6);
    }
};
// Класс холста
class Canvas {
    vector<shape*> figures; // вектор для хранения фигур
    HWND hWnd;
    HDC hdc;
public:
    Canvas() {
        hWnd = GetConsoleWindow(); // ссылка на окно
        hdc = GetDC(hWnd); // ссылка на контекст устройства графического 
    }
    ~Canvas() {
        ReleaseDC(hWnd, hdc);
    }
    void add(shape* s) {
        figures.push_back(s);
    }
    void clear() { // удаление всех фигур
        figures.clear();
    }
    void show() { // отображение графических примитивов вызовом метода show()
        for (size_t i = 0; i < figures.size(); i++)
            figures[i]->show(hdc);
    }
    void print() { // вывод списка
        cout << "Список фигур: " << endl;
        for (size_t i = 0; i < figures.size(); i++) {
            cout << i + 1 << " " << typeid(*figures[i]).name() << endl;
        }
    }
    void remove(int n) { // удаление фигуры
        if (n >= 0 && n < figures.size()) {
            delete figures[n];
            figures.erase(figures.begin() + n); //erase, чтобы удалить элемент в позиции n, Метод erase перемещает все последующие элементы на одну позицию назад
        }
        else {
            cout << "Неверно введеное число " << endl;
        }
    }
};


//Canvas.cpp
#include <conio.h>
#include <windows.h>
#include <vector>
#include <iostream>
#include"Canvas.h"
using namespace std;

int main() {
    setlocale(LC_ALL, "RU");
    Canvas c; // Создаем холст
    cout << "Меню: " << endl;
    cout << "1. Добавить точку" << endl;
    cout << "2. Добавить линию" << endl;
    cout << "3. Добавить эллипс" << endl;
    cout << "4. Добавить закрашенный эллипс" << endl;
    cout << "5. Добавить прямоуголник" << endl;
    cout << "6. Добавить закрашенный прямоуголник" << endl;
    cout << "7. Добавить многоугольник" << endl;
    cout << "8. Добавить закрашенный многоугольник" << endl;
    cout << "9. Удалить фигуру" << endl;
    cout << "10. Вывести список" << endl;
    cout << "11. Очистить список" << endl;
    cout << "12. Построить изображение" << endl;
    cout << "13. Выход" << endl;

    int choice;
    do {
        cout << "Выберите пункт меню: ";
        cin >> choice;
        switch (choice) {
        case 1: { //точка
            cout << endl;
            int x, y;
            cout << "Введите (через пробел) координаты для точки: ";
            cin >> x >> y;
            c.add((shape*)new point(x, y, RGB(255, 0, 0)));
            cout << endl;
            break;
        }
        case 2: { //линия
            cout << endl;
            int x1, y1, x2, y2;
            cout << "Введите (через пробел) координаты для первой точки: ";
            cin >> x1 >> y1;
            cout << "Введите (через пробел) координаты для второй точки: ";
            cin >> x2 >> y2;
            c.add(new line(x1, y1, x2, y2, RGB(0, 255, 255)));
            cout << endl;
            break;
        }
        case 3: { //эллипс
            cout << endl;
            int x1, y1, x2, y2;
            cout << "Введите (через пробел) координаты для первой точки: ";
            cin >> x1 >> y1;
            cout << "Введите (через пробел) координаты для второй точки: ";
            cin >> x2 >> y2;
            c.add((shape*)new ellipse(x1, y1, x2, y2, RGB(46, 139, 87)));
            cout << endl;
            break;
        }
        case 4: { //закрашенный эллипс
            cout << endl;
            int x1, y1, x2, y2;
            cout << "Введите (через пробел) координаты для первой точки: ";
            cin >> x1 >> y1;
            cout << "Введите (через пробел) координаты для второй точки: ";
            cin >> x2 >> y2;
            c.add((shape*)new ellipse(x1, y1, x2, y2, RGB(128, 0, 0), true, RGB(128, 128, 128)));
            cout << endl;
            break;
        }
        case 5: { //прямоугольник
            cout << endl;
            int x1, y1, x2, y2;
            cout << "Введите (через пробел) координаты для первой точки: ";
            cin >> x1 >> y1;
            cout << "Введите (через пробел) координаты для второй точки: ";
            cin >> x2 >> y2;
            c.add((shape*)new rectangle(x1, y1, x2, y2, RGB(255, 250, 205)));
            cout << endl;
            break;
        }
        case 6: { //закрашенный прямоугольник
            cout << endl;
            int x1, y1, x2, y2;
            cout << "Введите (через пробел) координаты для первой точки: ";
            cin >> x1 >> y1;
            cout << "Введите (через пробел) координаты для второй точки: ";
            cin >> x2 >> y2;
            c.add((shape*)new rectangle(x1, y1, x2, y2, RGB(240, 128, 128), true, RGB(238, 130, 238))); //сначала контур, потом закрашивание
            cout << endl;
            break;
        }
        case 7: { //многоугольник
            cout << endl;
            POINT points[6];
            for (int i = 0; i < 6; i++) {
                int x, y;
                cout << "Введите координаты для " << i + 1 << " точки: ";
                cin >> x >> y;
                points[i].x = x;
                points[i].y = y;
            }
            c.add((shape*)new polygon(points, RGB(160, 82, 45), false));
            cout << endl;
            break;
        }
        case 8: { //закрашенный многоугольник
            cout << endl;
            POINT points[6];
            for (int i = 0; i < 6; i++) {
                int x, y;
                cout << "Введите координаты для " << i + 1 << " точки: ";
                cin >> x >> y;
                points[i].x = x;
                points[i].y = y;
            }
            c.add((shape*)new polygon(points, RGB(102, 205, 170), true, RGB(255, 218, 185)));
            cout << endl;
            break;
        }
        case 9: { //удалить фигуру
            cout << endl;
            int in;
            cout << "Введите индекс фигуры: ";
            cin >> in;
            c.remove(in - 1);
            cout << endl;
            break;
        }
        case 10: {//вывести список
            cout << endl;
            c.print();
            cout << endl;
            break;
        }
        case 11: { //очистка холста
            cout << endl;
            c.clear();
            cout << endl;
            break;
        }
        case 12: { //построение 
            cout << endl;
            system("cls");
            c.show(); // Вывод графических примитивов на холст
            _getch();
            system("cls");
            cout << "Меню: " << endl;
            cout << "1. Добавить точку" << endl;
            cout << "2. Добавить линию" << endl;
            cout << "3. Добавить эллипс" << endl;
            cout << "4. Добавить закрашенный эллипс" << endl;
            cout << "5. Добавить прямоуголник" << endl;
            cout << "6. Добавить закрашенный прямоуголник" << endl;
            cout << "7. Добавить многоугольник" << endl;
            cout << "8. Добавить закрашенный многоугольник" << endl;
            cout << "9. Удалить фигуру" << endl;
            cout << "10. Вывести список" << endl;
            cout << "11. Очистить список" << endl;
            cout << "12. Построить изображение" << endl;
            cout << "13. Выход" << endl;
            break;
        }
        }
    } while (choice != 13);
    return 0;
}

/*цвета rgb
(0,0,0) - черный
(255,255,255)- белый
(255,0,0)- красный
(0,0,255)- синий
(255,255,0)- желтый
(0,255,255)- голубой
(46, 139, 87)- морская волна
(128,0,0)- бордовый
(128 128 128)- серый
(255, 250, 205)- лимонный шифон
(240, 128, 128)- светлый коралл
(238, 130, 238)- виолетта
(160, 82, 45) - сиена
(102, 205, 170)- средний аквамарин
(255, 218, 185)- персиковый

(0,255,0)- лайм
(255,0,255)- пурпурный
(136,0,255)- фиолетовый
(255,136,0)- оранжевый
(192 192 192)- серебрянный
(128,128,0)- оливковый
(0,128,0)- зеленый
(0,128,128)- бирюзовый
(102, 205, 170)- средний аквамарин
(255, 218, 185)- персиковый
*/
