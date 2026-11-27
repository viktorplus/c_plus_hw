#pragma once
/*
  WordList — словарь игры: чтение обычного и зашифрованного файла слов, запись зашифрованного,
  случайный выбор слова. Плюс собственное исключение WordFileError.

  Роль в архитектуре:
  - Слой хранения. HangmanApp держит объект WordList как поле words: в конструкторе загружает его из
    hangman_words.dat (loadEncrypted), в каждой партии берёт слово (pickRandom).
  - Режим --encrypt (HangmanApp::encryptWords): loadPlain(words.txt) -> saveEncrypted(hangman_words.dat).
  - Шифр приходит параметром const ICipher& — WordList не знает, что это XOR (инверсия зависимостей).

  Теория:
  - Собственное исключение (занятие 35): WordFileError наследуется от std::runtime_error, конструктор
    передаёт текст в базовый класс. Его можно поймать отдельно, а можно общим catch (const exception&),
    как это делает main — what() вернёт переданный текст.
  - Именованные конструкторы (фабричные статические методы): обычный конструктор закрыт (private),
    объект создаётся только через loadPlain / loadEncrypted. Имя метода говорит, ОТКУДА берутся слова,
    чего не может сказать перегруженный конструктор WordList(path).
  - Инвариант класса: закрытый конструктор бросает исключение на пустом списке. Раз объект создан,
    в нём есть хотя бы одно слово — и pickRandom не нужно проверять пустоту.
  - Статическая константа-член Header объявлена здесь, а определена в WordList.cpp: сделать строку
    static constexpr-полем, как int (см. HangmanGame::MaxMistakes), не получится — std::string может
    выделять память во время работы. А без inline (C++17) определение такого статического члена
    должно стоять ровно в одном .cpp.
  - std::filesystem::path (C++17) — тип пути к файлу; файловые потоки принимают его напрямую, а
    filename() отдаёт только имя без папок — для сообщений об ошибках.
  - std::mt19937& rng — генератор случайных чисел передаётся по ссылке: каждый вызов продвигает его
    состояние, и следующая партия получает другое слово. Копия давала бы одно и то же слово.

  Как это работает:
  - Файл words.txt: слова через пробелы или переводы строк, регистр любой.
  - Файл hangman_words.dat: XOR-шифр текста "HANGMAN-WORDS-1\n" + слова по одному в строке.
    После расшифровки заголовок проверяется: если он не совпал — файл испорчен или ключ другой.
*/
#include <filesystem>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>
#include "ICipher.h"

// Ошибка файла слов: не открылся, повреждён, ни одного слова (занятие 35: собственное исключение)
class WordFileError : public std::runtime_error
{
public:
    explicit WordFileError(const std::string& message) : std::runtime_error(message)   // текст уходит в базу, what() его вернёт
    {}
};

// Список слов для игры: чтение обычного и зашифрованного файла, запись зашифрованного, случайный выбор
class WordList
{
private:
    std::vector<std::string> words;

    static const std::string Header;   // первая строка расшифрованного текста: по ней проверяем ключ и целостность

    explicit WordList(const std::vector<std::string>& words);   // пустой список — исключение; private: создавать только через load...

    static std::string readAll(const std::filesystem::path& path);
    static std::vector<std::string> parse(const std::string& text);

public:
    static WordList loadPlain(const std::filesystem::path& path);
    static WordList loadEncrypted(const std::filesystem::path& path, const ICipher& cipher);
    void saveEncrypted(const std::filesystem::path& path, const ICipher& cipher) const;

    const std::string& pickRandom(std::mt19937& rng) const;
    size_t size() const;

    static bool isValidWord(const std::string& word);   // не меньше 3 строчных латинских букв
};
