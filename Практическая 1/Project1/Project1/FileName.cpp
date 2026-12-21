#include <iostream>

using namespace std;

int main()
{
	setlocale(0, "");
	int a, b;
	cout << " Введите первое целое число: ";
	cin >> a;
	cout << " Введите второе целое число: ";
	cin >> b;
	cout << " Произведение этих двух чисел: " << a * b;
	return 0;
}