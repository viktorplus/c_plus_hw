#pragma once
/*
  HangmanApp — консольное приложение «Виселица»: читает файл слов, показывает меню,
  ведёт партию, печатает статистику. Плюс служебный режим шифрования списка слов.
  (Этап 8: файл слов ищется только в текущей папке; поиск рядом с exe появится на этапе 9.)

  Роль в архитектуре:
  - Слой интерфейса и «склейка» всех классов: main создаёт один HangmanApp и вызывает run().
  - Владеет словарём (WordList words) и генератором случайных чисел (rng) — композиция: поля живут
    столько же, сколько само приложение.

  Теория:
  - Композиция вместо наследования: приложение не «является» словарём, оно «имеет» словарь.
  - Поле без конструктора по умолчанию: у WordList конструктор закрыт, объект можно получить только
    из loadEncrypted(...). Поэтому words инициализируется в списке инициализации конструктора
    HangmanApp — присвоить его позже в теле конструктора было бы нельзя.
  - static-члены: CipherKey и WordsFile одни на всю программу, им не нужен объект. Статический метод
    readLine не использует полей объекта; encryptWords вызывается из main вообще без объекта
    (HangmanApp::encryptWords(...)), потому что в режиме --encrypt словарь ещё не существует.
  - private-методы — шаги работы приложения, снаружи нужен только run().

  Как это работает:
  - Конструктор: WordList::loadEncrypted расшифровывает hangman_words.dat ключом CipherKey,
    rng получает seed. Любая ошибка здесь — исключение, которое ловит main.
  - run(): меню 1/2/0 в цикле; playGame() — одна партия; showRules() — правила.
*/
#include <filesystem>
#include <random>
#include <string>
#include "WordList.h"

// Консольное приложение: читает файл слов, показывает меню, ведёт игру и выводит статистику
class HangmanApp
{
private:
    static const std::string CipherKey;                      // ключ XOR — один для игры и для режима --encrypt
    static constexpr const char* WordsFile = "hangman_words.dat";   // константа времени компиляции прямо в классе

    WordList words;
    std::mt19937 rng;   // генератор случайных чисел: с одинаковым seed даёт одинаковую последовательность слов

    bool playGame();    // false — ввод закончился посреди игры
    void showRules() const;

    static bool readLine(const std::string& prompt, std::string& line);   // false — конец ввода (EOF)

public:
    explicit HangmanApp(unsigned seed);   // загружает словарь; ошибка файла — исключение

    void run();

    // Служебный режим: обычный список слов -> зашифрованный файл
    static void encryptWords(const std::filesystem::path& plainFile, const std::filesystem::path& encryptedFile);
};
