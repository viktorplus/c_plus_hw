/*
    Этап 1. Одна партия «Виселицы» в одном файле, без классов.
    Слово пока записано прямо в программе. Ввод читается целыми строками (getline),
    поэтому программу можно запускать со сценарием, перенаправленным на вход.
    На этапе 2 правила игры переедут в класс HangmanGame.
*/
#define NOMINMAX            // запретить макросы min/max из windows.h
#include <windows.h>        // SetConsoleOutputCP, SetConsoleCP
#include <cctype>           // tolower
#include <iostream>
#include <string>

using namespace std;

const int MaxMistakes = 6;   // столько ошибок допускается: голова, туловище, две руки, две ноги

// Читает строку целиком и обрезает пробелы по краям. false — конец ввода (EOF)
bool readLine(const string& prompt, string& line)
{
    cout << prompt;
    if (!getline(cin, line))
    {
        cout << endl;   // перевод строки после подсказки, чтобы следующий вывод начался с новой строки
        return false;
    }
    size_t first = line.find_first_not_of(" \t\r");   // '\r' — страховка: CRT в текстовом режиме сам убирает \r из \r\n
    size_t last = line.find_last_not_of(" \t\r");
    line = first == string::npos ? "" : line.substr(first, last - first + 1);   // строка из одних пробелов -> пустая
    return true;
}

// Слово с пробелами между буквами, чтобы подчёркивания не сливались: "_a__" -> "_ a _ _"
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
    SetConsoleOutputCP(65001);   // вывод в консоль — в UTF-8
    SetConsoleCP(65001);         // ввод с консоли — тоже в UTF-8

    cout << "======= Гра «Шибениця» =======" << endl;

    string word = "apple";              // загаданное слово (пока прямо в коде; на этапе 6 — из файла)
    string hidden(word.size(), '_');    // что видит игрок: столько же '_', сколько букв в слове
    string letters;                     // буквы игрока в порядке ввода, без повторов
    int mistakes = 0;

    cout << endl << "Комп'ютер загадав слово з " << word.size() << " літер." << endl;
    // Партия идёт, пока в hidden есть закрытые места и ошибок меньше предела
    while (hidden.find('_') != string::npos && mistakes < MaxMistakes)
    {
        cout << endl << "Слово: " << spaced(hidden) << endl
             << "Помилок: " << mistakes << " з " << MaxMistakes
             << " | Літери: " << spaced(letters) << endl;

        string input;
        if (!readLine("Ваша літера: ", input))
        {
            break;                               // ввод закончился: выходим из цикла, итог всё равно печатаем
        }
        if (input.size() != 1)                   // кириллическая буква в UTF-8 — это 2 байта, сюда же и "ab"
        {
            cout << "Введіть одну латинську літеру (a-z)." << endl;
            continue;
        }

        char letter = static_cast<char>(tolower(static_cast<unsigned char>(input[0])));   // 'E' и 'e' — одна буква
        if (letter < 'a' || letter > 'z')
        {
            cout << "Введіть одну латинську літеру (a-z)." << endl;   // цифра, знак: попыткой не считается
        }
        else if (letters.find(letter) != string::npos)
        {
            cout << "Цю літеру ви вже називали, спроба не рахується." << endl;
        }
        else
        {
            letters += letter;                   // новая буква — это попытка
            if (word.find(letter) == string::npos)
            {
                mistakes++;
                cout << "Такої літери немає." << endl;
            }
            else
            {
                for (size_t i = 0; i < word.size(); i++)   // открываем КАЖДОЕ вхождение буквы
                {
                    if (word[i] == letter)
                    {
                        hidden[i] = letter;
                    }
                }
                cout << "Є така літера!" << endl;
            }
        }
    }

    cout << endl;
    if (hidden.find('_') == string::npos)
    {
        cout << "Слово: " << spaced(hidden) << endl << "Перемога! Ви вгадали слово." << endl;
    }
    else if (mistakes >= MaxMistakes)
    {
        cout << "Поразка! Шибениця збудована." << endl;
    }
    else
    {
        cout << "Введення закінчилося, гру перервано." << endl;   // ни победы, ни поражения: вышли по EOF
    }
    return 0;
}
