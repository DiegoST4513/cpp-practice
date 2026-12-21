#include <windows.h>
#include <clocale>
#include <cmath>
#include <iostream>
#include <vector>

// Класс для вычисления средних значений набора чисел
class AverageCalculator
{
private:
    // Данные (поля)
    std::vector<double> numbers;

public:
    // Добавляет число в набор
    void addNumber(double num)
    {
        numbers.push_back(num);
    }

    // Возвращает среднее арифметическое. Для пустого набора возвращает 0
    double getAverage() const
    {
        if (numbers.empty())
        {
            return 0;
        }

        double sum = 0;
        for (double num : numbers)
        {
            sum += num;
        }
        return sum / numbers.size();
    }

    // Возвращает среднее геометрическое.
    // Если набор пуст или в нем есть неположительные числа, возвращает -1
    double getGeometricMean() const
    {
        if (numbers.empty())
        {
            return -1;
        }

        double logSum = 0;
        for (double num : numbers)
        {
            if (num <= 0)
            {
                return -1;
            }
            logSum += std::log(num);
        }
        return std::exp(logSum / numbers.size());
    }

    // Очищает все числа
    void reset()
    {
        numbers.clear();
    }

    // Возвращает количество чисел в наборе
    int getCount() const
    {
        return static_cast<int>(numbers.size());
    }

    // Выводит результаты вычислений
    void showResults() const
    {
        std::cout << "Количество чисел: " << getCount() << std::endl;
        if (numbers.empty())
        {
            std::cout << "Нет чисел для вычисления средних значений" << std::endl;
            return;
        }

        std::cout << "Среднее арифметическое: " << getAverage() << std::endl;

        double geometricMean = getGeometricMean();
        if (geometricMean < 0)
        {
            std::cout << "Среднее геометрическое: невозможно вычислить (есть неположительные числа)" << std::endl;
        }
        else
        {
            std::cout << "Среднее геометрическое: " << geometricMean << std::endl;
        }
    }
};

int main()
{
    SetConsoleCP(1251);       // кодировка ввода консоли
    SetConsoleOutputCP(1251); // кодировка вывода консоли
    setlocale(LC_ALL, "Russian");

    AverageCalculator calculator;

    std::cout << "Набор чисел: 2, 4, 8" << std::endl;
    calculator.addNumber(2);
    calculator.addNumber(4);
    calculator.addNumber(8);
    calculator.showResults();

    std::cout << std::endl << "Добавляем число 10" << std::endl;
    calculator.addNumber(10);
    calculator.showResults();

    std::cout << std::endl << "Очищаем набор (reset)" << std::endl;
    calculator.reset();
    calculator.showResults();

    std::cout << std::endl << "Набор чисел: 5, -3" << std::endl;
    calculator.addNumber(5);
    calculator.addNumber(-3);
    calculator.showResults();

    // Пауза, чтобы окно консоли не закрылось сразу при запуске двойным щелчком
    std::cout << std::endl << "Нажмите Enter для выхода...";
    std::cin.get();
    return 0;
}
