/*
  WordList.cpp — чтение и разбор обычного файла слов, случайный выбор.

  Теория:
  - Чтение файла целиком: buffer << file.rdbuf() переливает всё содержимое файлового буфера
    в ostringstream одним выражением; str() отдаёт результат строкой.
  - istringstream и оператор >>: чтение строки из потока по словам. >> пропускает любые пробельные
    символы (пробел, табуляция, перевод строки), поэтому формат words.txt свободный.
  - for (char& c : word) — цикл по ссылкам: изменение c меняет саму строку word.
  - uniform_int_distribution<size_t>(0, n - 1) — равномерное распределение на отрезке [0, n-1]
    (обе границы включены); генератор mt19937 даёт «сырые» числа, распределение превращает их в индекс.
  - RAII: ifstream закрывает файл в деструкторе, close() не нужен.

  Как это работает:
  - loadPlain: readAll -> parse -> закрытый конструктор (пустой результат -> WordFileError).
*/
#include "WordList.h"
#include <cctype>
#include <fstream>
#include <sstream>

using namespace std;

WordList::WordList(const vector<string>& words) : words(words)
{
    if (words.empty())   // инвариант: в созданном WordList всегда есть хотя бы одно слово
    {
        throw WordFileError("У файлі немає жодного слова з латинських літер");
    }
}

// Весь файл одной строкой (текстовый режим; на этапе 7 станет двоичным)
string WordList::readAll(const filesystem::path& path)
{
    ifstream file(path);
    if (!file.is_open())
    {
        throw WordFileError("Не вдалося відкрити файл " + path.filename().string());
    }
    ostringstream buffer;
    buffer << file.rdbuf();   // всё содержимое файла — в строковый поток
    return buffer.str();
}

// Слова разделены пробелами или строками. Заглавные буквы становятся строчными, слова из других символов пропускаются
vector<string> WordList::parse(const string& text)
{
    vector<string> result;
    istringstream in(text);
    string word;
    while (in >> word)   // >> пропускает пробелы и переводы строк, читает до следующего пробельного символа
    {
        for (char& c : word)
        {
            c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
        }
        if (isValidWord(word))
        {
            result.push_back(word);
        }
    }
    return result;
}

WordList WordList::loadPlain(const filesystem::path& path)
{
    return WordList(parse(readAll(path)));
}

const string& WordList::pickRandom(mt19937& rng) const
{
    // words не пуст (инвариант конструктора), поэтому words.size() - 1 не «перевернётся» в огромное число
    uniform_int_distribution<size_t> index(0, words.size() - 1);   // равномерно: каждое слово с одинаковой вероятностью
    return words[index(rng)];
}

size_t WordList::size() const
{
    return words.size();
}

bool WordList::isValidWord(const string& word)
{
    // find_first_not_of ищет первый символ НЕ из набора; npos — таких нет, то есть только a..z
    return word.size() >= 3 && word.find_first_not_of("abcdefghijklmnopqrstuvwxyz") == string::npos;
}
