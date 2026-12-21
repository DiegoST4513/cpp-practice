#include <stdexcept>
#include <iostream>
#include <clocale>
using namespace std;
// Структура для вычисления периметров фигур (вариант 3)
struct PerimeterOperations {
    // Число пи
    static constexpr double PI = 3.14159265358979323846;

    // Периметр квадрата: P = 4 * a
    static double squarePerimeter(double side) {
        if (side <= 0) {
            throw invalid_argument("Сторона квадрата должна быть положительной");
        }
        return 4.0 * side;
    }

    // Периметр прямоугольника: P = 2 * (a + b)
    static double rectanglePerimeter(double a, double b) {
        if (a <= 0 || b <= 0) {
            throw invalid_argument("Стороны прямоугольника должны быть положительными");
        }
        return 2.0 * (a + b);
    }

    // Периметр треугольника: P = a + b + c (с проверкой неравенства треугольника)
    static double trianglePerimeter(double a, double b, double c) {
        if (a <= 0 || b <= 0 || c <= 0) {
            throw invalid_argument("Стороны треугольника должны быть положительными");
        }
        if (a + b <= c || a + c <= b || b + c <= a) {
            throw invalid_argument("Треугольник с такими сторонами не существует");
        }
        return a + b + c;
    }

    // Длина окружности: C = 2 * pi * r
    static double circleCircumference(double radius) {
        if (radius <= 0) {
            throw invalid_argument("Радиус должен быть положительным");
        }
        return 2.0 * PI * radius;
    }
};

#ifndef UNIT_TESTING
int main() {
    setlocale(0, "");
    cout << "Периметр квадрата со стороной 5: " << PerimeterOperations::squarePerimeter(5) << endl;
    cout << "Периметр прямоугольника 4 x 6: " << PerimeterOperations::rectanglePerimeter(4, 6) << endl;
    cout << "Периметр треугольника 3, 4, 5: " << PerimeterOperations::trianglePerimeter(3, 4, 5) << endl;
    cout << "Длина окружности радиуса 2: " << PerimeterOperations::circleCircumference(2) << endl;
    return 0;
}
#endif
