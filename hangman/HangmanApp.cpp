#define NOMINMAX
#include <windows.h>
#include "HangmanApp.h"
#include <chrono>
#include <iostream>
#include "Gallows.h"
#include "GameStats.h"
#include "HangmanGame.h"
#include "XorCipher.h"

using namespace std;

const string HangmanApp::CipherKey = "Shybenytsia";

HangmanApp::HangmanApp(unsigned seed)
    : words(WordList::loadEncrypted(locateWordsFile(), XorCipher(CipherKey))), rng(seed)
{}

// Поточна папка — запуск із Visual Studio; папка exe — запуск exe з будь-якого місця
filesystem::path HangmanApp::locateWordsFile()
{
    if (filesystem::exists(WordsFile))
    {
        return WordsFile;
    }
    // TODO: шлях до exe довший за MAX_PATH обрізається, помилка GetModuleFileNameW не перевіряється
    wchar_t exePath[MAX_PATH];
    DWORD length = GetModuleFileNameW(nullptr, exePath, MAX_PATH);
    filesystem::path besideExe = filesystem::path(wstring(exePath, length)).parent_path() / WordsFile;
    if (filesystem::exists(besideExe))
    {
        return besideExe;
    }
    throw WordFileError(string("Файл ") + WordsFile + " не знайдено ні в поточній папці, ні поруч з exe. "
                        "Створіть його командою: Exam4.Hangman.exe --encrypt words.txt " + WordsFile);
}

// Читає рядок і обрізає пробіли по краях
bool HangmanApp::readLine(const string& prompt, string& line)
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

// "_a__" -> "_ a _ _"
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
            return;
        }
        if (choice == "1")
        {
            if (!playGame())
            {
                return;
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
    HangmanGame game(words.pickRandom(rng));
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
            break;                               // підсумок і статистику все одно друкуємо
        }
        if (input.size() != 1)                   // сюди ж потрапляє кирилиця: у UTF-8 це 2 байти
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

    // Перевіряємо, що записаний файл читається назад
    WordList check = WordList::loadEncrypted(encryptedFile, cipher);
    cout << "Зашифровано слів: " << list.size() << " -> " << encryptedFile.filename().string()
         << " (перевірка читання: прочитано слів " << check.size() << ")" << endl;
}
