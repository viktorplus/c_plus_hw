#include "WordList.h"
#include <cctype>
#include <fstream>
#include <sstream>

using namespace std;

const string WordList::Header = "HANGMAN-WORDS-1";

WordList::WordList(const vector<string>& words) : words(words)
{
    if (words.empty())
    {
        throw WordFileError("У файлі немає жодного слова з латинських літер");
    }
}

// binary: у зашифрованих даних можуть бути будь-які байти, зокрема '\r' і '\n'
string WordList::readAll(const filesystem::path& path)
{
    ifstream file(path, ios::binary);
    if (!file.is_open())
    {
        throw WordFileError("Не вдалося відкрити файл " + path.filename().string());
    }
    ostringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

// Слова через пробіли або рядки; регістр приводиться до нижнього, невалідні слова мовчки пропускаються
vector<string> WordList::parse(const string& text)
{
    vector<string> result;
    istringstream in(text);
    string word;
    while (in >> word)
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

WordList WordList::loadEncrypted(const filesystem::path& path, const ICipher& cipher)
{
    string text = cipher.decrypt(readAll(path));
    if (text.compare(0, Header.size() + 1, Header + "\n") != 0)
    {
        throw WordFileError("Файл " + path.filename().string() + " пошкоджено або зашифровано іншим ключем");
    }
    return WordList(parse(text.substr(Header.size() + 1)));
}

// Формат до шифрування: заголовок, далі по слову в рядку
void WordList::saveEncrypted(const filesystem::path& path, const ICipher& cipher) const
{
    string text = Header + "\n";
    for (const string& word : words)
    {
        text += word + "\n";
    }
    ofstream file(path, ios::binary);
    if (!file.is_open())
    {
        throw WordFileError("Не вдалося створити файл " + path.filename().string());
    }
    // TODO: стан потоку після запису не перевіряється
    file << cipher.encrypt(text);
}

const string& WordList::pickRandom(mt19937& rng) const
{
    uniform_int_distribution<size_t> index(0, words.size() - 1);   // words не порожній — гарантує конструктор
    return words[index(rng)];
}

size_t WordList::size() const
{
    return words.size();
}

bool WordList::isValidWord(const string& word)
{
    return word.size() >= 3 && word.find_first_not_of("abcdefghijklmnopqrstuvwxyz") == string::npos;
}
