#include <clocale>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <windows.h>

// Настройки пользователя, которые сохраняются в файл
struct Settings
{
    std::string drink;
    std::string backgroundColor;
};

const std::string SETTINGS_FILE = "settings.txt";
const std::size_t MAX_DRINK_LENGTH = 50;

// Проверяет, что цвет входит в список допустимых
bool isColorValid(const std::string& color)
{
    return color == "black" || color == "red" || color == "blue" ||
        color == "green" || color == "yellow" || color == "white";
}

// Проверяет название еды: не пустое, не из одних пробелов, не длиннее 50 символов
bool isDrinkValid(const std::string& drink)
{
    return drink.find_first_not_of(' ') != std::string::npos &&
        drink.size() <= MAX_DRINK_LENGTH;
}

// Устанавливает цвет фона консоли по названию
void setConsoleBackground(const std::string& color)
{
    if (color == "red")
    {
        system("color 4F"); // красный фон + белый текст
    }
    else if (color == "blue")
    {
        system("color 1F"); // синий фон + белый текст
    }
    else if (color == "green")
    {
        system("color 2F"); // зелёный фон + белый текст
    }
    else if (color == "yellow")
    {
        system("color 60"); // жёлтый фон + чёрный текст
    }
    else if (color == "white")
    {
        system("color 70"); // белый фон + чёрный текст
    }
    else
    {
        system("color 0F"); // по умолчанию: чёрный фон + белый текст
    }
}

// Читает настройки из файла. Возвращает false, если файла нет или он повреждён
bool loadSettings(Settings& settings)
{
    std::ifstream fin(SETTINGS_FILE);
    if (!fin.is_open())
    {
        return false;
    }

    std::getline(fin, settings.drink);
    std::getline(fin, settings.backgroundColor);
    fin.close();

    return isDrinkValid(settings.drink) && isColorValid(settings.backgroundColor);
}

// Записывает настройки в файл (прежнее содержимое заменяется)
void saveSettings(const Settings& settings)
{
    std::ofstream fout(SETTINGS_FILE);
    fout << settings.drink << '\n' << settings.backgroundColor << '\n';
    fout.close();
}

// Запрашивает ответ y/n, пока не будет введено корректное значение
bool askYesNo(const std::string& question)
{
    std::string answer;
    while (true)
    {
        std::cout << question;
        if (!std::getline(std::cin, answer))
        {
            return false; // поток ввода закрыт
        }

        if (answer == "y" || answer == "Y")
        {
            return true;
        }
        if (answer == "n" || answer == "N")
        {
            return false;
        }
        std::cout << "Ошибка: введите y или n." << std::endl;
    }
}

// Запрашивает любимую еду, пока не будет введено корректное значение
std::string readDrink()
{
    std::string drink;
    while (true)
    {
        std::cout << "Введите любимый напиток: ";
        if (!std::getline(std::cin, drink))
        {
            return "Не указано"; // поток ввода закрыт
        }

        if (isDrinkValid(drink))
        {
            return drink;
        }
        std::cout << "Ошибка: название не должно быть пустым и длиннее "
            << MAX_DRINK_LENGTH << " символов." << std::endl;
    }
}

// Запрашивает цвет фона, пока не будет введено допустимое название
std::string readColor()
{
    std::string color;
    while (true)
    {
        std::cout << "Введите цвет фона консоли (black, red, blue, green, yellow, white): ";
        if (!std::getline(std::cin, color))
        {
            return "black"; // поток ввода закрыт
        }

        if (isColorValid(color))
        {
            return color;
        }
        std::cout << "Ошибка: такого цвета нет в списке." << std::endl;
    }
}

// Пункт 1 варианта: сохранить и вывести любимую еду
void processFavoriteDrink(Settings& settings, bool isFirstRun)
{
    if (isFirstRun)
    {
        settings.drink = readDrink();
        saveSettings(settings);
        std::cout << "Любимый напиток сохранен!" << std::endl;
    }
    else
    {
        std::cout << "Любимый напиток: " << settings.drink << std::endl;
        if (askYesNo("Хотите изменить любимый напиток? (y/n): "))
        {
            settings.drink = readDrink();
            saveSettings(settings);
            std::cout << "Любимый напиток обновлен!" << std::endl;
        }
    }
}

// Пункт 2 варианта: сохранить цвет фона консоли и восстанавливать его при запуске
void processBackgroundColor(Settings& settings, bool isFirstRun)
{
    if (isFirstRun)
    {
        settings.backgroundColor = readColor();
    }
    else
    {
        std::cout << "Сохраненный цвет фона: " << settings.backgroundColor << std::endl;
        if (askYesNo("Хотите изменить цвет фона? (y/n): "))
        {
            settings.backgroundColor = readColor();
        }
    }

    setConsoleBackground(settings.backgroundColor);
    saveSettings(settings);
    std::cout << "Цвет фона консоли: " << settings.backgroundColor << std::endl;
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    Settings settings = { "", "black" };
    bool isFirstRun = !loadSettings(settings);

    if (isFirstRun)
    {
        std::cout << "Файл настроек не найден. Первый запуск." << std::endl;
    }
    else
    {
        // Восстанавливаем сохраненный цвет фона сразу при запуске
        setConsoleBackground(settings.backgroundColor);
        std::cout << "Настройки загружены из файла " << SETTINGS_FILE << std::endl;
    }

    processFavoriteDrink(settings, isFirstRun);
    processBackgroundColor(settings, isFirstRun);
    return 0;
}