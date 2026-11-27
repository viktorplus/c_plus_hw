/*
    Этап 8. Приложение HangmanApp (HangmanApp.h/.cpp): меню, правила, несколько партий подряд.
    Всё, что на этапе 7 было свободными функциями в main.cpp (readLine, spaced, playGame,
    encryptWords), переехало в класс. main только выбирает режим и ловит ошибки.
*/
#define NOMINMAX
#include <windows.h>
#include <iostream>
#include <random>
#include <string>
#include "HangmanApp.h"

using namespace std;

int main(int argc, char* argv[])
{
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    try
    {
        string mode = argc > 1 ? argv[1] : "";
        if (mode == "--encrypt" && argc == 4)
        {
            HangmanApp::encryptWords(argv[2], argv[3]);   // статический метод: объект приложения не нужен
            return 0;
        }

        HangmanApp app(random_device{}());   // конструктор расшифровывает hangman_words.dat
        app.run();
    }
    catch (const exception& e)
    {
        cout << "Помилка: " << e.what() << endl;
        return 1;
    }
    return 0;
}
