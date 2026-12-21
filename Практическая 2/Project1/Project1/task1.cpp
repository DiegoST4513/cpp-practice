#include <clocale>
#include <iostream>
#include <vector>
#include <stdexcept>
using namespace std;

// Рекурсивная функция: вычисление факториала числа n
long long factorial(int n)
{
    if (n <= 1)
        return 1;
    return n * factorial(n - 1);
}

// Задание 1: цикл и рекурсия
void task1()
{
    for (int i = 1; i <= 10; i++)
    {
        long long f = factorial(i);
        cout << "i = " << i << ", i! = " << f << endl;
    }
}

// Деление с проверкой делителя
int divide(int a, int b)
{
    if (b == 0)
        throw invalid_argument("Деление на ноль");
    return a / b;
}

// Задание 2: исключения
void task2()
{
    try
    {
        cout << "10 / 2 = " << divide(10, 2) << endl;
        cout << "10 / 0 = " << divide(10, 0) << endl;
    }
    catch (const invalid_argument& e)
    {
        cout << "Исключение: " << e.what() << endl;
    }

    vector<int> arr = { 1, 2, 3, 4, 5 };
    try
    {
        cout << "arr.at(2) = " << arr.at(2) << endl;
        cout << "arr.at(10) = " << arr.at(10) << endl;
    }
    catch (const out_of_range&)
    {
        cout << "Исключение: выход за границы массива" << endl;
    }
}

// Проверка числа на простоту (перебор делителей)
bool isPrime(int n)
{
    if (n < 2)
        return false;
    for (int d = 2; d * d <= n; d++)
    {
        if (n % d == 0)
            return false;
    }
    return true;
}

// Задание 3: интенсивные вычисления и выделение памяти
void task3()
{
    int count = 0;
    for (int n = 2; n <= 3000000; n++)
    {
        if (isPrime(n))
            count++;
    }
    cout << "Простых чисел до 3000000: " << count << endl;

    vector<vector<int>> data;
    for (int i = 0; i < 200; i++)
        data.push_back(vector<int>(100000, i));

    long long sum = 0;
    for (const auto& row : data)
        for (int x : row)
            sum += x;
    cout << "Сумма элементов: " << sum << endl;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    int choice;
    cout << "1 - Цикл и рекурсия" << endl;
    cout << "2 - Исключения" << endl;
    cout << "3 - Интенсивные вычисления" << endl;
    cout << "Выберите задание: ";
    cin >> choice;

    switch (choice)
    {
        case 1: task1(); break;
        case 2: task2(); break;
        case 3: task3(); break;
        default: cout << "Неверный выбор" << endl;
    }
    return 0;
}
