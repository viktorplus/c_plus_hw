#pragma once
#include <filesystem>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>
#include "ICipher.h"

class WordFileError : public std::runtime_error
{
public:
    explicit WordFileError(const std::string& message) : std::runtime_error(message)
    {}
};

// Словник гри: читання/запис файлу слів, випадковий вибір слова
class WordList
{
private:
    std::vector<std::string> words;

    static const std::string Header;   // за ним перевіряємо ключ і цілісність файлу

    explicit WordList(const std::vector<std::string>& words);   // порожній список — виняток

    static std::string readAll(const std::filesystem::path& path);
    static std::vector<std::string> parse(const std::string& text);

public:
    static WordList loadPlain(const std::filesystem::path& path);
    static WordList loadEncrypted(const std::filesystem::path& path, const ICipher& cipher);
    void saveEncrypted(const std::filesystem::path& path, const ICipher& cipher) const;

    const std::string& pickRandom(std::mt19937& rng) const;
    size_t size() const;

    static bool isValidWord(const std::string& word);   // щонайменше 3 малі латинські літери
};
