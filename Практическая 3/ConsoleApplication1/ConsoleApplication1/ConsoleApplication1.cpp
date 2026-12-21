#include <clocale>
#include <iostream>

/// <summary>
/// Вычисляет площадь параллелограмма по основанию и высоте
/// </summary>
/// <param name="base">Длина основания параллелограмма</param>
/// <param name="height">Высота, проведенная к основанию</param>
/// <returns>Площадь параллелограмма</returns>
/// <remarks>Если основание или высота не больше нуля, возвращает -1</remarks>
double calculateParallelogramArea(double base, double height)
{
    if (base <= 0 || height <= 0) // +1 к n2
    {
        return -1; // +1 к n1
    }

    double area = base * height; // +1 к n1
    return area; // +1 к n1
}

int main()
{
    setlocale(LC_ALL, "Russian");

    double firstArea = calculateParallelogramArea(6, 4);
    double secondArea = calculateParallelogramArea(7.5, 2.2);
    double invalidArea = calculateParallelogramArea(-3, 5);

    std::cout << "Площадь параллелограмма 6 x 4: " << firstArea << std::endl;
    std::cout << "Площадь параллелограмма 7.5 x 2.2: " << secondArea << std::endl;
    std::cout << "Площадь параллелограмма -3 x 5: " << invalidArea << " (некорректные размеры)" << std::endl;
    return 0;
}