#pragma once
#include <filesystem>
#include <random>
#include <string>
#include "WordList.h"

// Консольний застосунок: меню, гра, статистика
class HangmanApp
{
private:
    static const std::string CipherKey;
    static constexpr const char* WordsFile = "hangman_words.dat";

    WordList words;
    std::mt19937 rng;

    bool playGame();    // false — введення закінчилося посеред гри
    void showRules() const;

    static std::filesystem::path locateWordsFile();   // поточна папка, потім папка exe
    static bool readLine(const std::string& prompt, std::string& line);   // false — EOF

public:
    explicit HangmanApp(unsigned seed);

    void run();

    // Режим --encrypt: звичайний список слів -> зашифрований файл
    static void encryptWords(const std::filesystem::path& plainFile, const std::filesystem::path& encryptedFile);
};
