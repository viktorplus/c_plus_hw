#include "HangmanGame.h"
#include <cctype>

using namespace std;

HangmanGame::HangmanGame(const string& word) : word(word), hidden(word.size(), '_'), mistakes(0)
{}

// Не перевіряє isOver(): викликати лише поки гра триває
GuessResult HangmanGame::guess(char letter)
{
    letter = static_cast<char>(tolower(static_cast<unsigned char>(letter)));
    if (letter < 'a' || letter > 'z')
    {
        return GuessResult::Invalid;
    }
    if (letters.find(letter) != string::npos)
    {
        return GuessResult::Repeated;
    }
    letters += letter;

    if (word.find(letter) == string::npos)
    {
        mistakes++;
        return GuessResult::Miss;
    }
    for (size_t i = 0; i < word.size(); i++)
    {
        if (word[i] == letter)
        {
            hidden[i] = letter;
        }
    }
    return GuessResult::Hit;
}

bool HangmanGame::isWon() const
{
    return hidden.find('_') == string::npos;
}

bool HangmanGame::isLost() const
{
    return mistakes >= MaxMistakes;
}

bool HangmanGame::isOver() const
{
    return isWon() || isLost();
}

const string& HangmanGame::getWord() const
{
    return word;
}

const string& HangmanGame::getHidden() const
{
    return hidden;
}

const string& HangmanGame::getLetters() const
{
    return letters;
}

int HangmanGame::getMistakes() const
{
    return mistakes;
}

// Спроба — кожна нова латинська літера; повтори й некоректне введення не рахуються
int HangmanGame::getAttempts() const
{
    return static_cast<int>(letters.size());
}
