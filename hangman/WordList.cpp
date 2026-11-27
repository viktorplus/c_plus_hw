/*
  WordList.cpp — чтение, разбор и запись файлов слов.

  Теория:
  - Двоичный режим ios::binary: в текстовом режиме Windows превращает "\r\n" в "\n" при чтении и
    "\n" в "\r\n" при записи. Для зашифрованных данных это порча: после XOR в них может оказаться любой
    байт, в том числе '\r' или '\n'. В двоичном режиме байты читаются и пишутся как есть.
  - Чтение файла целиком: buffer << file.rdbuf() переливает всё содержимое файлового буфера
    в ostringstream одним выражением; str() отдаёт результат строкой.
  - istringstream и оператор >>: чтение строки из потока по словам. >> пропускает любые пробельные
    символы (пробел, табуляция, перевод строки), поэтому формат words.txt свободный.
  - for (char& c : word) — цикл по ссылкам: изменение c меняет саму строку word.
  - string::compare(позиция, длина, другая): сравнивает кусок строки с другой строкой, 0 — равны.
    Если текст короче заголовка, сравнивается то, что есть, и результат не 0 — выхода за границу нет.
  - substr(Header.size() + 1) — всё после заголовка и его '\n'.
  - uniform_int_distribution<size_t>(0, n - 1) — равномерное распределение на отрезке [0, n-1]
    (обе границы включены); генератор mt19937 даёт «сырые» числа, распределение превращает их в индекс.
  - RAII: ifstream/ofstream закрывают файл в деструкторе, close() не нужен.

  Как это работает:
  - loadPlain: readAll -> parse -> закрытый конструктор (пустой результат -> WordFileError).
  - loadEncrypted: readAll -> cipher.decrypt -> проверка заголовка -> parse остатка -> конструктор.
  - saveEncrypted: собирает "заголовок\nслово\nслово\n...", шифрует и пишет в файл двоичным режимом.
  Поэтому зашифрованный файл получается ровно из тех слов, что прошли фильтр isValidWord.
*/
#include "WordList.h"
#include <cctype>
#include <fstream>
#include <sstream>

using namespace std;

// Определение статической константы, объявленной в WordList.h
const string WordList::Header = "HANGMAN-WORDS-1";

WordList::WordList(const vector<string>& words) : words(words)
{
    if (words.empty())   // инвариант: в созданном WordList всегда есть хотя бы одно слово
    {
        throw WordFileError("У файлі немає жодного слова з латинських літер");
    }
}

// Весь файл одной строкой. Режим binary: в зашифрованных данных могут быть любые байты, в том числе '\r' и '\n'
string WordList::readAll(const filesystem::path& path)
{
    ifstream file(path, ios::binary);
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
        // Слабое место: неподходящее слово (меньше 3 букв, цифры, кириллица) отбрасывается молча — пользователь
        // не узнает, что часть его списка не попала в словарь. Видно только по числу «Зашифровано слів: N».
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

WordList WordList::loadEncrypted(const filesystem::path& path, const ICipher& cipher)
{
    string text = cipher.decrypt(readAll(path));
    // После правильной расшифровки текст начинается с заголовка. Иначе файл испорчен или ключ другой
    if (text.compare(0, Header.size() + 1, Header + "\n") != 0)
    {
        throw WordFileError("Файл " + path.filename().string() + " пошкоджено або зашифровано іншим ключем");
    }
    return WordList(parse(text.substr(Header.size() + 1)));   // разбираем всё, что после заголовка
}

// Формат до шифрования: строка-заголовок, дальше по слову в строке
void WordList::saveEncrypted(const filesystem::path& path, const ICipher& cipher) const
{
    string text = Header + "\n";
    for (const string& word : words)
    {
        text += word + "\n";
    }
    ofstream file(path, ios::binary);   // создаёт файл или стирает существующий
    if (!file.is_open())
    {
        throw WordFileError("Не вдалося створити файл " + path.filename().string());
    }
    // Слабое место: состояние потока после записи не проверяется. Если запись не удалась (например,
    // закончилось место на диске), ошибка будет молчаливой; заметить её можно только по проверочному
    // чтению в HangmanApp::encryptWords (ошибка заголовка или меньшее число прочитанных слов).
    file << cipher.encrypt(text);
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
