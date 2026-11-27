/*
    Этап 5. Статистика партии: класс GameStats (GameStats.h/.cpp).
    После партии печатается то, что требует условие экзамена: время, количество попыток,
    искомое слово, буквы игрока. Время партии измеряем здесь, в main, и передаём в GameStats.
*/
#define NOMINMAX
#include <windows.h>
#include <chrono>           // steady_clock, duration
#include <iostream>
#include <string>
#include "Gallows.h"
#include "GameStats.h"
#include "HangmanGame.h"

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
    auto start = chrono::steady_clock::now();    // момент начала партии; steady_clock не прыгает при смене системного времени

    cout << endl << "Комп'ютер загадав слово з " << game.getWord().size() << " літер." << endl;
    while (!game.isOver())
    {
        cout << endl << Gallows(game.getMistakes())   // временный объект: живёт до конца выражения
             << "Слово: " << spaced(game.getHidden()) << endl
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
    chrono::duration<double> elapsed = chrono::steady_clock::now() - start;   // длительность партии в секундах

    cout << endl;
    if (game.isWon())
    {
        cout << "Слово: " << spaced(game.getHidden()) << endl << "Перемога! Ви вгадали слово." << endl;
    }
    else if (game.isLost())
    {
        cout << Gallows(game.getMistakes()) << "Поразка! Шибениця збудована." << endl;   // фигура целиком
    }
    else
    {
        cout << "Введення закінчилося, гру перервано." << endl;
    }
    cout << GameStats(game, elapsed.count());   // снимок итога партии; count() — число секунд
    return 0;
}
