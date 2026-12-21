#include "pch.h"
#include "CppUnitTest.h"
#define UNIT_TESTING
#include "..\ConsoleApplication1\ConsoleApplication1.cpp"
#include "..\ConsoleApplication2\ConsoleApplication2.cpp"


using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(AreaCalculatorTests) // Класс для группировки тестов
    {
    public:
        // Позитивный тест 1: площадь прямоугольника с корректными сторонами
        TEST_METHOD(TestRectangleArea_ValidSides_ReturnsCorrectArea)
        {
            // Arrange (Подготовка)
            double length = 5.0;
            double width = 4.0;

            // Act (Действие)
            double result = AreaCalculator::rectangleArea(length, width);

            // Assert (Проверка)
            Assert::AreEqual(20.0, result, 0.0001);
        }

        // Позитивный тест 2: площадь круга с корректным радиусом
        TEST_METHOD(TestCircleArea_ValidRadius_ReturnsCorrectArea)
        {
            // Arrange
            double radius = 2.0;

            // Act
            double result = AreaCalculator::circleArea(radius);

            // Assert
            Assert::AreEqual(12.5664, result, 0.0001);
        }

        // Негативный тест 1: отрицательная высота треугольника
        TEST_METHOD(TestTriangleArea_NegativeHeight_ThrowsException)
        {
            // Assert (ожидаем исключение при вызове функции)
            Assert::ExpectException<std::invalid_argument>(callTriangleAreaWithNegativeHeight);
        }
        // Негативный тест 2: нулевой радиус круга
        TEST_METHOD(TestCircleArea_ZeroRadius_ThrowsException)
        {
            // Assert
            Assert::ExpectException<std::invalid_argument>(callCircleAreaWithZeroRadius);
        }

        // Тест для функции напарника (структура: PerimeterOperations, функция: rectanglePerimeter)
        TEST_METHOD(TestRectanglePerimeter_ValidSides_ReturnsCorrectPerimeter)
        {
            // Arrange (Подготовка)
            double a = 1.0;
            double b = 2.0;

            // Act (Действие)
            double result = PerimeterOperations::rectanglePerimeter(a, b);

            // Assert (Проверка)
            Assert::AreEqual(6.0, result, 0.0001);
        }

    private:
        // Вспомогательные функции для негативных тестов
        static void callTriangleAreaWithNegativeHeight()
        {
            AreaCalculator::triangleArea(5.0, -3.0); // высота < 0
        }

        static void callCircleAreaWithZeroRadius()
        {
            AreaCalculator::circleArea(0.0); // радиус = 0
        }
    };
}