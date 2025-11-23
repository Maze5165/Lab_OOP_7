#include <iostream>
#include <cmath>
#include <stdexcept>

using namespace std;

struct Point {
    double x, y;
};

class EmptyEx {};

class IndepEx {
public:
    Point p1, p2;
    IndepEx(Point a, Point b) : p1(a), p2(b) {}
};

class HeirEx : public runtime_error {
public:
    Point p1, p2;
    HeirEx(Point a, Point b) : runtime_error("Точки збігаються"), p1(a), p2(b) {}
};

double calcDist(Point a, Point b) {
    if (a.x == b.x && a.y == b.y) return -1;
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

double func1(Point a, Point b) {
    if (a.x == b.x && a.y == b.y) throw invalid_argument("Точки збігаються");
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

double func2(Point a, Point b) throw() {
    if (a.x == b.x && a.y == b.y) return 0;
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

double func3(Point a, Point b) throw(logic_error) {
    if (a.x == b.x && a.y == b.y) throw logic_error("Точки збігаються");
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

double func4(Point a, Point b) throw(HeirEx) {
    if (a.x == b.x && a.y == b.y) throw HeirEx(a, b);
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

int main() {
    setlocale(LC_ALL, "Ukrainian");
    Point p1 = { 2, 2 };
    Point p2 = { 2, 2 };

    try {
        cout << "Func 1: " << func1(p1, p2) << endl;
    }
    catch (const exception& e) {
        cout << "Помилка 1: " << e.what() << endl;
    }

    double res2 = func2(p1, p2);
    if (res2 == 0) cout << "Помилка 2: Повернуто нульову відстань" << endl;

    try {
        cout << "Func 3: " << func3(p1, p2) << endl;
    }
    catch (const logic_error& e) {
        cout << "Помилка 3: " << e.what() << endl;
    }

    try {
        cout << "Func 4: " << func4(p1, p2) << endl;
    }
    catch (const HeirEx& e) {
        cout << "Помилка 4: " << e.what() << endl;
    }

    return 0;
}