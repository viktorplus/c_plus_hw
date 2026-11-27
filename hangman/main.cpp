/*
    Этап 2. Класс HangmanGame — правила одной партии.
    Состояние партии (слово, открытые буквы, ошибки) и правила хода переехали из main в класс.
    main только печатает и читает. Весь код пока в одном файле; на этапе 3 разнесём его по файлам.
    Поведение программы не изменилось: вывод на тех же сценариях совпадает с этапом 1.
*/
#define NOMINMAX
#include <windows.h>
#include <cctype>
#include <iostream>
#include <string>

using namespace std;

// ===== GuessResult: чем закончилась одна попытка =====
// enum class — перечисление с областью видимости: значения пишутся как GuessResult::Hit
enum class GuessResult
{
    Hit,        // буква есть в слове
    Miss,       // буквы нет: +1 ошибка
    Repeated,   // эту букву уже называли: попытка не считается
    Invalid     // не латинская буква: попытка не считается
};

// ===== HangmanGame: правила игры без ввода и вывода =====
class HangmanGame
{
private:
    string word;      // загаданное слово
    string hidden;    // что видит игрок: '_' на месте неоткрытых букв
    string letters;   // буквы игрока в порядке ввода, без повторов
    int mistakes;

public:
    static constexpr int MaxMistakes = 6;   // одна константа на весь класс, известная при компиляции

    explicit HangmanGame(const string& word);   // explicit: строку нельзя неявно превратить в игру

    GuessResult guess(char letter);   // единственный метод, который меняет состояние партии

    bool isWon() const;               // const: метод не меняет объект
    bool isLost() const;
    bool isOver() const;

    const string& getWord() const;    // ссылка на поле без копирования; изменить поле через неё нельзя
    const string& getHidden() const;
    const string& getLetters() const;
    int getMistakes() const;
    int getAttempts() const;          // число разных латинских букв, которые назвал игрок
};

// Определения методов вне класса: имя уточняется именем класса HangmanGame::
// Список инициализации: hidden — строка из word.size() символов '_'; letters — пустая строка по умолчанию
HangmanGame::HangmanGame(const string& word) : word(word), hidden(word.size(), '_'), mistakes(0)
{}

GuessResult HangmanGame::guess(char letter)
{
    letter = static_cast<char>(tolower(static_cast<unsigned char>(letter)));   // 'E' и 'e' — одна и та же буква
    if (letter < 'a' || letter > 'z')
    {
        return GuessResult::Invalid;   // ранний выход: состояние не меняется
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

int HangmanGame::getAttempts() const
{
    return static_cast<int>(letters.size());   // size() возвращает size_t, явно приводим к int
}

// ===== Ввод и вывод: свободные функции, как на этапе 1 =====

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

    HangmanGame game("apple");   // вся партия — один объект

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
        switch (game.guess(input[0]))   // реакция на каждый из четырёх исходов попытки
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
