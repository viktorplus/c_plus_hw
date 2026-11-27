/*
    Этап 6. Словарь из файла: класс WordList (WordList.h/.cpp) и случайный выбор слова.
    Слово больше не записано в коде: программа читает words.txt из текущей папки и выбирает
    случайное слово генератором mt19937. Партия переехала в функцию playGame.
    Ошибка файла слов — исключение WordFileError, его ловит main: «Помилка: ...» и код возврата 1.
*/
#define NOMINMAX
#include <windows.h>
#include <chrono>
#include <iostream>
#include <random>           // random_device, mt19937
#include <string>
#include "Gallows.h"
#include "GameStats.h"
#include "HangmanGame.h"
#include "WordList.h"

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

// Одна партия с заданным словом. false — ввод закончился посреди игры
bool playGame(const string& word)
{
    HangmanGame game(word);
    auto start = chrono::steady_clock::now();
    bool inputEnded = false;

    cout << endl << "Комп'ютер загадав слово з " << game.getWord().size() << " літер." << endl;
    while (!game.isOver())
    {
        cout << endl << Gallows(game.getMistakes())
             << "Слово: " << spaced(game.getHidden()) << endl
             << "Помилок: " << game.getMistakes() << " з " << HangmanGame::MaxMistakes
             << " | Літери: " << spaced(game.getLetters()) << endl;

        string input;
        if (!readLine("Ваша літера: ", input))
        {
            inputEnded = true;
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
    chrono::duration<double> elapsed = chrono::steady_clock::now() - start;

    cout << endl;
    if (game.isWon())
    {
        cout << "Слово: " << spaced(game.getHidden()) << endl << "Перемога! Ви вгадали слово." << endl;
    }
    else if (game.isLost())
    {
        cout << Gallows(game.getMistakes()) << "Поразка! Шибениця збудована." << endl;
    }
    else
    {
        cout << "Введення закінчилося, гру перервано." << endl;
    }
    cout << GameStats(game, elapsed.count());
    return !inputEnded;
}

int main()
{
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    try
    {
        WordList words = WordList::loadPlain("words.txt");   // относительный путь — от текущей рабочей папки
        mt19937 rng(random_device{}());   // random_device даёт начальное значение, mt19937 — быстрые псевдослучайные числа

        cout << "======= Гра «Шибениця» =======" << endl;
        cout << "Слів у словнику: " << words.size() << endl;
        playGame(words.pickRandom(rng));
    }
    catch (const exception& e)
    {
        // нет файла слов или в нём ни одного подходящего слова: сообщаем и выходим с кодом 1
        cout << "Помилка: " << e.what() << endl;
        return 1;
    }
    return 0;
}
