#include <clocale>
#include <iostream>
#include <stdexcept>

// Структура для вычисления площадей геометрических фигур
struct AreaCalculator
{
    // Число пи (в структуре все члены по умолчанию public)
    static constexpr double PI = 3.14159265358979323846;

    // Площадь треугольника по основанию и высоте
    static double triangleArea(double base, double height)
    {
        if (base <= 0 || height <= 0)
        {
            throw std::invalid_argument("Основание и высота должны быть положительными");
        }
        return 0.5 * base * height;
    }

    // Площадь прямоугольника по длине и ширине
    static double rectangleArea(double length, double width)
    {
        if (length <= 0 || width <= 0)
        {
            throw std::invalid_argument("Длина и ширина должны быть положительными");
        }
        return length * width;
    }

    // Площадь круга по радиусу
    static double circleArea(double radius)
    {
        if (radius <= 0)
        {
            throw std::invalid_argument("Радиус должен быть положительным");
        }
        return PI * radius * radius;
    }

    // Площадь трапеции по двум основаниям и высоте
    static double trapezoidArea(double baseA, double baseB, double height)
    {
        if (baseA <= 0 || baseB <= 0 || height <= 0)
        {
            throw std::invalid_argument("Основания и высота должны быть положительными");
        }
        return (baseA + baseB) / 2 * height;
    }
};

#ifndef UNIT_TESTING
int main()
{
    setlocale(LC_ALL, "Russian");

    // Статические методы вызываются через ИМЯ_СТРУКТУРЫ::ИМЯ_МЕТОДА()
    std::cout << "Площадь треугольника (основание 6, высота 4): "
        << AreaCalculator::triangleArea(6, 4) << std::endl;
    std::cout << "Площадь прямоугольника (5 x 4): "
        << AreaCalculator::rectangleArea(5, 4) << std::endl;
    std::cout << "Площадь круга (радиус 2): "
        << AreaCalculator::circleArea(2) << std::endl;
    std::cout << "Площадь трапеции (основания 3 и 5, высота 4): "
        << AreaCalculator::trapezoidArea(3, 5, 4) << std::endl;

    try
    {
        std::cout << "Площадь круга (радиус -1): " << AreaCalculator::circleArea(-1) << std::endl;
    }
    catch (const std::invalid_argument& e)
    {
        std::cout << "Ошибка: " << e.what() << std::endl;
    }
    return 0;
}
#endif