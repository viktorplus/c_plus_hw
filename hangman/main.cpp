/*
    Этап 0. Пустой проект.
    Проверяем три вещи: проект собирается, программа запускается,
    кириллица (украинские буквы) и кавычки «» выводятся в консоль без «кракозябр».
*/
#define NOMINMAX            // запретить макросы min/max из windows.h: они ломают std::min/std::max
#include <windows.h>        // SetConsoleOutputCP, SetConsoleCP
#include <iostream>

using namespace std;

int main()
{
    SetConsoleOutputCP(65001);   // вывод в консоль — в UTF-8 (65001 — номер кодовой страницы UTF-8)
    SetConsoleCP(65001);         // ввод с консоли — тоже в UTF-8

    cout << "======= Гра «Шибениця» =======" << endl;   // заголовок игры — та же строка, что в готовом проекте
    return 0;
}
