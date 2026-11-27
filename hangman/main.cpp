/*
    Этап 7. Шифрованный словарь: интерфейс ICipher, XOR-шифр XorCipher, запись и чтение
    зашифрованного файла в WordList.
    Игра теперь читает hangman_words.dat (зашифрованный список). Сам файл делает режим
    --encrypt: Hangman.exe --encrypt words.txt hangman_words.dat
*/
#define NOMINMAX
#include <windows.h>
#include <chrono>
#include <filesystem>
#include <iostream>
#include <random>
#include <string>
#include "Gallows.h"
#include "GameStats.h"
#include "HangmanGame.h"
#include "WordList.h"
#include "XorCipher.h"

using namespace std;

const string CipherKey = "Shybenytsia";                     // ключ XOR — один для игры и для режима --encrypt
constexpr const char* WordsFile = "hangman_words.dat";      // зашифрованный словарь в текущей папке

// Режим --encrypt: обычный список слов -> зашифрованный файл, затем проверочное чтение
void encryptWords(const filesystem::path& plainFile, const filesystem::path& encryptedFile)
{
    XorCipher cipher(CipherKey);
    WordList list = WordList::loadPlain(plainFile);
    list.saveEncrypted(encryptedFile, cipher);   // XorCipher передаётся туда, где ждут const ICipher&

    // Сразу проверяем, что записанный файл читается обратно
    WordList check = WordList::loadEncrypted(encryptedFile, cipher);
    cout << "Зашифровано слів: " << list.size() << " -> " << encryptedFile.filename().string()
         << " (перевірка читання: прочитано слів " << check.size() << ")" << endl;
}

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

int main(int argc, char* argv[])   // argc — число аргументов, argv[0] — путь к самой программе
{
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    try
    {
        string mode = argc > 1 ? argv[1] : "";   // первый аргумент после имени exe (или пусто)
        if (mode == "--encrypt" && argc == 4)
        {
            encryptWords(argv[2], argv[3]);       // char* неявно превращается в filesystem::path
            return 0;
        }

        // Временный XorCipher живёт до конца этого выражения — loadEncrypted не сохраняет ссылку на шифр
        WordList words = WordList::loadEncrypted(WordsFile, XorCipher(CipherKey));
        mt19937 rng(random_device{}());

        cout << "======= Гра «Шибениця» =======" << endl;
        cout << "Слів у словнику: " << words.size() << endl;
        playGame(words.pickRandom(rng));
    }
    catch (const exception& e)
    {
        // нет файла слов, файл испорчен или зашифрован другим ключом: сообщаем и выходим с кодом 1
        cout << "Помилка: " << e.what() << endl;
        return 1;
    }
    return 0;
}
