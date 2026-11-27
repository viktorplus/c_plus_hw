#pragma once
#include <string>

enum class GuessResult
{
    Hit,
    Miss,
    Repeated,   // літеру вже називали, спроба не рахується
    Invalid     // не латинська літера, спроба не рахується
};

// Правила однієї гри, без введення й виведення
class HangmanGame
{
private:
    std::string word;
    std::string hidden;    // '_' на місці невідкритих літер
    std::string letters;   // літери гравця в порядку введення, без повторів
    int mistakes;

public:
    static constexpr int MaxMistakes = 6;

    explicit HangmanGame(const std::string& word);

    GuessResult guess(char letter);

    bool isWon() const;
    bool isLost() const;
    bool isOver() const;

    const std::string& getWord() const;
    const std::string& getHidden() const;
    const std::string& getLetters() const;
    int getMistakes() const;
    int getAttempts() const;
};
