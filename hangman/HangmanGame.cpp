/*
  HangmanGame.cpp — реализация правил игры.

  Теория:
  - Список инициализации: hidden(word.size(), '_') вызывает конструктор string(количество, символ) —
    строка из стольких подчёркиваний, сколько букв в слове. Поля инициализируются в порядке их
    объявления в классе (word, hidden, letters, mistakes), а не в порядке записи в списке. Здесь
    hidden использует параметр word, а не поле, так что порядок не важен; letters не упомянуто
    в списке и создаётся пустой строкой конструктором по умолчанию.
  - tolower(static_cast<unsigned char>(c)): функции из <cctype> принимают int, который должен быть
    либо EOF, либо значением unsigned char. char на MSVC знаковый, байты больше 127 (например, первый
    байт кириллической буквы в UTF-8) были бы отрицательными — это неопределённое поведение.
    Поэтому сначала приводим к unsigned char, а результат — обратно к char.
  - string::find возвращает позицию или string::npos («не найдено»). Сравнение с npos — стандартный
    способ спросить «есть ли символ в строке».
  - Ранний return: guess проверяет «плохие» случаи первыми и сразу выходит. Основной путь (новая буква)
    остаётся без лишней вложенности.

  Как это работает (guess):
  1. Буква приводится к нижнему регистру: 'E' и 'e' — одна и та же буква.
  2. Не a..z -> Invalid; уже есть в letters -> Repeated. В обоих случаях состояние не меняется.
  3. Буква дописывается в letters (это и есть «попытка», см. getAttempts).
  4. Нет в слове -> mistakes++ и Miss; есть -> в hidden открываются ВСЕ её позиции и Hit.
*/
#include "HangmanGame.h"
#include <cctype>

using namespace std;

HangmanGame::HangmanGame(const string& word) : word(word), hidden(word.size(), '_'), mistakes(0)
{}

// Слабое место: guess не проверяет, что партия уже закончена (isOver). После поражения вызов guess
// продолжил бы считать ошибки и попытки. В программе это не проявляется — HangmanApp::playGame
// вызывает guess только в цикле while (!game.isOver()), — но защиту держит вызывающий код, а не класс.
GuessResult HangmanGame::guess(char letter)
{
    letter = static_cast<char>(tolower(static_cast<unsigned char>(letter)));   // 'E' и 'e' — одна и та же буква
    if (letter < 'a' || letter > 'z')
    {
        return GuessResult::Invalid;   // цифра, знак, байт кириллицы — попыткой не считается
    }
    if (letters.find(letter) != string::npos)
    {
        return GuessResult::Repeated;
    }
    letters += letter;

    if (word.find(letter) == string::npos)
    {
        mistakes++;
        return GuessResult::Miss;
    }
    for (size_t i = 0; i < word.size(); i++)   // открываем КАЖДОЕ вхождение буквы
    {
        if (word[i] == letter)
        {
            hidden[i] = letter;
        }
    }
    return GuessResult::Hit;
}

bool HangmanGame::isWon() const
{
    return hidden.find('_') == string::npos;   // ни одного закрытого места не осталось
}

bool HangmanGame::isLost() const
{
    return mistakes >= MaxMistakes;
}

bool HangmanGame::isOver() const
{
    return isWon() || isLost();
}

const string& HangmanGame::getWord() const
{
    return word;
}

const string& HangmanGame::getHidden() const
{
    return hidden;
}

const string& HangmanGame::getLetters() const
{
    return letters;
}

int HangmanGame::getMistakes() const
{
    return mistakes;
}

// Попытка — каждая новая латинская буква. Повторы и некорректный ввод попытками не считаются
int HangmanGame::getAttempts() const
{
    return static_cast<int>(letters.size());   // size() возвращает size_t, явно приводим к int
}
