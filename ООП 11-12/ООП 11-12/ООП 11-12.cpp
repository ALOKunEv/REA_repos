#include <iostream>
#include <vector>
using namespace std;

class Base {
public: 
	virtual void show() const {};
};
template <class T> 
class point2D {
	T x;
	T y;
public:
	point2D(T _x, T _y) : x(_x), y(_y) {};
};

template <class T>
class Z {
	T z;
public:
	Z(_z) : z(_z) {};
};

template <class T>
class H {
	T h;
public: 
	H(_h) : h(_h) {};
};

template <class T>
class point3Dh : public point2D<T>, public z<T>, public h<T>, public Base {
public:
	point3Dh(T _x, T _y, T _z, T _h) : point2D(_x, _y), Z(_z), H(_h) {};
	void show() const override {
		cout << "X: " << this->x << " " << "Y: " << this->y << " " <<
			"Z: " << this->z << " " << "H: " << this->h << endl;
	}
 };
int main() {
	vector<Base*> v;
	v.push_back(new point3Dh<int>(1, 2, 3, 4));
	v.push_back(new point3Dh<short>(2, 2, 3, 3));
	v.push_back(new point3Dh<double>(1.2, 2.3, 3.4, 4.1));
	v.push_back(new point3Dh<float>(1.4, 2.3, 3.2, 4.1));
	v.push_back(new point3Dh<long>(1234, 2345, 33456, 45678));
	for (int i; i < 5; i++) {
		v[0]->show();
	}
	return 0;
}