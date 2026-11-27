/*
  HangmanApp.cpp — меню, ход партии, режим шифрования.
  (Этап 8: файл слов читается из текущей папки; поиск рядом с exe появится на этапе 9.)

  Теория:
  - Временный объект в списке инициализации: XorCipher(CipherKey) создаётся прямо в аргументе
    loadEncrypted и привязывается к параметру const ICipher&. Временный объект живёт до конца полного
    выражения — этого хватает, потому что WordList не сохраняет ссылку на шифр, а только пользуется ею.
  - Определение статического члена: const string HangmanApp::CipherKey объявлен в классе, а определён
    (и получает значение) здесь, ровно в одном .cpp.
  - static у spaced() — внутреннее связывание, функция видна только в этом файле.

  Как это работает:
  - run(): заголовок и число слов, затем цикл меню: 1 — playGame(), 2 — showRules(), 0 — «До побачення!»;
    другой ввод — подсказка. Конец ввода в меню — тихий выход; конец ввода в партии — playGame вернёт
    false, и run() тоже завершится.
  - playGame(): то, что на этапе 7 было функцией в main.cpp, теперь метод: слово берётся из поля words
    генератором-полем rng, поэтому следующая партия получает следующее случайное слово.
  - encryptWords(): words.txt -> WordList -> зашифрованный файл, затем сразу читает его обратно
    и печатает, сколько слов записано и сколько прочитано.
*/
#include "HangmanApp.h"
#include <chrono>
#include <iostream>
#include "Gallows.h"
#include "GameStats.h"
#include "HangmanGame.h"
#include "XorCipher.h"

using namespace std;

// Слабое место: ключ шифра записан прямо в исходнике (и попадает в exe открытым текстом). Для учебного
// XOR это осознанное решение (см. XorCipher.h), но любой, у кого есть программа, может расшифровать словарь.
const string HangmanApp::CipherKey = "Shybenytsia";

HangmanApp::HangmanApp(unsigned seed)
    : words(WordList::loadEncrypted(WordsFile, XorCipher(CipherKey))), rng(seed)   // временный XorCipher живёт до конца этого выражения
{}

// Читает строку целиком и обрезает пробелы по краям. false — конец ввода (EOF)
bool HangmanApp::readLine(const string& prompt, string& line)
{
    cout << prompt;
    if (!getline(cin, line))
    {
        cout << endl;   // перевод строки после подсказки, чтобы следующий вывод начался с новой строки
        return false;
    }
    size_t first = line.find_first_not_of(" \t\r");
    size_t last = line.find_last_not_of(" \t\r");
    line = first == string::npos ? "" : line.substr(first, last - first + 1);   // строка из одних пробелов -> пустая
    return true;
}

// Слово с пробелами между буквами, чтобы подчёркивания не сливались: "_a__" -> "_ a _ _"
static string spaced(const string& text)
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

void HangmanApp::run()
{
    cout << "======= Гра «Шибениця» =======" << endl;
    cout << "Слів у словнику: " << words.size() << endl;
    while (true)
    {
        cout << endl << "1. Нова гра" << endl << "2. Правила гри" << endl << "0. Вихід" << endl;
        string choice;
        if (!readLine("Ваш вибір: ", choice))
        {
            return;                              // EOF в меню — тихо завершаем
        }
        if (choice == "1")
        {
            if (!playGame())
            {
                return;                          // ввод закончился посреди партии — дальше читать нечего
            }
        }
        else if (choice == "2")
        {
            showRules();
        }
        else if (choice == "0")
        {
            cout << "До побачення!" << endl;
            return;
        }
        else
        {
            cout << "Немає такого пункту. Введіть 1, 2 або 0." << endl;
        }
    }
}

bool HangmanApp::playGame()
{
    HangmanGame game(words.pickRandom(rng));     // rng продвигается: следующая партия получит другое случайное слово
    auto start = chrono::steady_clock::now();    // steady_clock не прыгает, если поменяют системное время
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
            break;                               // выходим из цикла, но итог и статистику всё равно печатаем
        }
        if (input.size() != 1)                   // кириллическая буква в UTF-8 — это 2 байта, сюда же и "ab"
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
        cout << Gallows(game.getMistakes()) << "Поразка! Шибениця збудована." << endl;
    }
    else
    {
        cout << "Введення закінчилося, гру перервано." << endl;   // ни победы, ни поражения: вышли по EOF
    }
    cout << GameStats(game, elapsed.count());
    return !inputEnded;
}

void HangmanApp::showRules() const
{
    cout << endl
         << "Правила гри «Шибениця»:" << endl
         << "- комп'ютер загадує англійське слово, ви бачите лише його довжину (_ _ _ _);" << endl
         << "- за хід називаєте одну латинську літеру; якщо вона є у слові, відкриваються всі її входження;" << endl
         << "- якщо літери немає, на шибениці з'являється ще одна частина фігури;" << endl
         << "- " << HangmanGame::MaxMistakes << " помилок — фігура готова, ви програли; відкрили всі літери — виграли;" << endl
         << "- повторна літера і некоректне введення спробою не вважаються." << endl;
}

void HangmanApp::encryptWords(const filesystem::path& plainFile, const filesystem::path& encryptedFile)
{
    XorCipher cipher(CipherKey);
    WordList list = WordList::loadPlain(plainFile);
    list.saveEncrypted(encryptedFile, cipher);

    // Сразу проверяем, что записанный файл читается обратно
    WordList check = WordList::loadEncrypted(encryptedFile, cipher);
    cout << "Зашифровано слів: " << list.size() << " -> " << encryptedFile.filename().string()
         << " (перевірка читання: прочитано слів " << check.size() << ")" << endl;
}
