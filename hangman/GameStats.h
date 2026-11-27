#pragma once
#include <ostream>
#include <string>
#include "HangmanGame.h"

// Підсумок завершеної гри: час, спроби, слово, літери гравця
class GameStats
{
private:
    std::string result;    // «перемога», «поразка» або «перервано»
    double seconds;
    int attempts;
    int mistakes;
    std::string word;
    std::string letters;

public:
    GameStats(const HangmanGame& game, double seconds);

    friend std::ostream& operator<<(std::ostream& out, const GameStats& stats);
};
