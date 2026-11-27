#pragma once
/*
  HangmanApp — консольное приложение «Виселица»: находит и читает файл слов, показывает меню,
  ведёт партию, печатает статистику. Плюс служебный режим шифрования списка слов.

  Роль в архитектуре:
  - Слой интерфейса и «склейка» всех классов: main создаёт один HangmanApp и вызывает run().
  - Владеет словарём (WordList words) и генератором случайных чисел (rng) — композиция: поля живут
    столько же, сколько само приложение.
  - Использует HangmanGame (правила), Gallows и GameStats (вывод), XorCipher (через ICipher в WordList).

  Теория:
  - Композиция вместо наследования: приложение не «является» словарём, оно «имеет» словарь.
  - Поле без конструктора по умолчанию: у WordList конструктор закрыт, объект можно получить только
    из loadEncrypted(...). Поэтому words инициализируется в списке инициализации конструктора
    HangmanApp — присвоить его позже в теле конструктора было бы нельзя.
  - static-члены: CipherKey и WordsFile одни на всю программу, им не нужен объект. Статические методы
    locateWordsFile и readLine не используют полей объекта; encryptWords вызывается из main вообще без
    объекта (HangmanApp::encryptWords(...)), потому что в режиме --encrypt словарь ещё не существует.
  - static constexpr const char* WordsFile — константа времени компиляции, указатель на строковый
    литерал; её можно определить прямо в классе. А static const std::string CipherKey определяется
    в HangmanApp.cpp (std::string не может быть constexpr-полем так же просто, как int или указатель).
  - std::mt19937 — генератор псевдослучайных чисел «вихрь Мерсенна». При одинаковом начальном
    значении (seed) он выдаёт одинаковую последовательность — поэтому --seed делает игру повторяемой.
  - private-методы — шаги работы приложения, снаружи нужен только run().

  Как это работает:
  - Конструктор: locateWordsFile() находит hangman_words.dat, WordList::loadEncrypted расшифровывает
    его ключом CipherKey, rng получает seed. Любая ошибка здесь — исключение, которое ловит main.
  - run(): меню 1/2/0 в цикле; playGame() — одна партия; showRules() — правила.
  - readLine: каждая строка ввода читается целиком; конец ввода (EOF) завершает программу без ошибки.
*/
#include <filesystem>
#include <random>
#include <string>
#include "WordList.h"

// Консольное приложение: ищет и читает файл слов, показывает меню, ведёт игру и выводит статистику
class HangmanApp
{
private:
    static const std::string CipherKey;                      // ключ XOR — один для игры и для режима --encrypt
    // Префикс hangman_ — чтобы не столкнуться с файлами других проектов курса в общей папке сборки.
    // В этом проекте exe собирается в x64\Debug рядом с .vcxproj, и сборка копирует туда же
    // hangman_words.dat (элемент CopyFileToFolders в Exam4.Hangman.vcxproj).
    static constexpr const char* WordsFile = "hangman_words.dat";   // причина префикса — из исходного курса: там все exe лежали в одной x64\Debug

    WordList words;
    std::mt19937 rng;   // генератор случайных чисел: с одинаковым seed даёт одинаковую последовательность слов

    bool playGame();    // false — ввод закончился посреди игры
    void showRules() const;

    static std::filesystem::path locateWordsFile();   // текущая папка, затем папка exe; не нашли — WordFileError
    static bool readLine(const std::string& prompt, std::string& line);   // false — конец ввода (EOF)

public:
    explicit HangmanApp(unsigned seed);   // загружает словарь; ошибка файла — исключение

    void run();

    // Служебный режим: обычный список слов -> зашифрованный файл
    static void encryptWords(const std::filesystem::path& plainFile, const std::filesystem::path& encryptedFile);
};
