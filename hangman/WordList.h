#pragma once
/*
  WordList — словарь игры: чтение обычного файла слов и случайный выбор слова.
  Плюс собственное исключение WordFileError.
  (Этап 6: только обычный файл words.txt. Шифрованный файл появится на этапе 7.)

  Теория:
  - Собственное исключение: WordFileError наследуется от std::runtime_error, конструктор
    передаёт текст в базовый класс. Его можно поймать отдельно, а можно общим catch (const exception&),
    как это делает main — what() вернёт переданный текст.
  - Именованный конструктор (фабричный статический метод): обычный конструктор закрыт (private),
    объект создаётся только через loadPlain. Имя метода говорит, ОТКУДА берутся слова.
  - Инвариант класса: закрытый конструктор бросает исключение на пустом списке. Раз объект создан,
    в нём есть хотя бы одно слово — и pickRandom не нужно проверять пустоту.
  - std::filesystem::path (C++17) — тип пути к файлу; файловые потоки принимают его напрямую, а
    filename() отдаёт только имя без папок — для сообщений об ошибках.
  - std::mt19937& rng — генератор случайных чисел передаётся по ссылке: каждый вызов продвигает его
    состояние, и следующий выбор даст другое слово. Копия давала бы одно и то же слово.

  Как это работает:
  - Файл words.txt: слова через пробелы или переводы строк, регистр любой.
  - Берутся слова не короче 3 латинских букв; остальные пропускаются.
*/
#include <filesystem>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

// Ошибка файла слов: не открылся, ни одного слова
class WordFileError : public std::runtime_error
{
public:
    explicit WordFileError(const std::string& message) : std::runtime_error(message)   // текст уходит в базу, what() его вернёт
    {}
};

// Список слов для игры: чтение обычного файла и случайный выбор
class WordList
{
private:
    std::vector<std::string> words;

    explicit WordList(const std::vector<std::string>& words);   // пустой список — исключение; private: создавать только через loadPlain

    static std::string readAll(const std::filesystem::path& path);
    static std::vector<std::string> parse(const std::string& text);

public:
    static WordList loadPlain(const std::filesystem::path& path);

    const std::string& pickRandom(std::mt19937& rng) const;
    size_t size() const;

    static bool isValidWord(const std::string& word);   // не меньше 3 строчных латинских букв
};
