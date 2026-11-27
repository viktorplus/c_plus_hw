/*
    Этап 3. Классы в отдельных файлах.
    GuessResult и HangmanGame переехали в HangmanGame.h (объявления) и HangmanGame.cpp (определения).
    В main.cpp остались ввод и вывод. Поведение не изменилось: вывод совпадает с этапом 2 байт в байт.
*/
#define NOMINMAX
#include <windows.h>
#include <iostream>
#include <string>
#include "HangmanGame.h"    // свой заголовок — в кавычках: ищется сначала рядом с main.cpp

using namespace std;

// Читает строку целиком и обрезает пробелы по краям. false — конец ввода (EOF)
bool readLine(const string& prompt, string& line)
{
    cout << prompt;
    if (!getline(cin, line))
    {
        cout << endl;
        return false;
    }
    size_t first = line.find_first_not_of(" \t\r");
    size_t last = line.find_last_not_of(" \t\r");
    line = first == string::npos ? "" : line.substr(first, last - first + 1);
    return true;
}

// Слово с пробелами между буквами: "_a__" -> "_ a _ _"
string spaced(const string& text)
{
    string result;
    for (char c : text)
    {
        if (!result.empty())
        {
            result += ' ';
        }
        result += c;
    }
    return result;
}

int main()
{
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    cout << "======= Гра «Шибениця» =======" << endl;

    HangmanGame game("apple");

    cout << endl << "Комп'ютер загадав слово з " << game.getWord().size() << " літер." << endl;
    while (!game.isOver())
    {
        cout << endl << "Слово: " << spaced(game.getHidden()) << endl
             << "Помилок: " << game.getMistakes() << " з " << HangmanGame::MaxMistakes
             << " | Літери: " << spaced(game.getLetters()) << endl;

        string input;
        if (!readLine("Ваша літера: ", input))
        {
            break;
        }
        if (input.size() != 1)
        {
            cout << "Введіть одну латинську літеру (a-z)." << endl;
            continue;
        }
        switch (game.guess(input[0]))
        {
        case GuessResult::Hit:      cout << "Є така літера!" << endl; break;
        case GuessResult::Miss:     cout << "Такої літери немає." << endl; break;
        case GuessResult::Repeated: cout << "Цю літеру ви вже називали, спроба не рахується." << endl; break;
        case GuessResult::Invalid:  cout << "Введіть одну латинську літеру (a-z)." << endl; break;
        }
    }

    cout << endl;
    if (game.isWon())
    {
        cout << "Слово: " << spaced(game.getHidden()) << endl << "Перемога! Ви вгадали слово." << endl;
    }
    else if (game.isLost())
    {
        cout << "Поразка! Шибениця збудована." << endl;
    }
    else
    {
        cout << "Введення закінчилося, гру перервано." << endl;
    }
    return 0;
}
