#include "GameStats.h"
#include <iomanip>
#include <sstream>

using namespace std;

GameStats::GameStats(const HangmanGame& game, double seconds)
    : result(game.isWon() ? "перемога" : game.isLost() ? "поразка" : "перервано"),
      seconds(seconds), attempts(game.getAttempts()), mistakes(game.getMistakes()),
      word(game.getWord()), letters(game.getLetters())
{}

// "a" -> "a, e"
static void addLetter(string& list, char letter)
{
    list += list.empty() ? string(1, letter) : string(", ") + letter;
}

static string orDash(const string& list)
{
    return list.empty() ? "-" : list;
}

ostream& operator<<(ostream& out, const GameStats& stats)
{
    string all, hits, misses;
    for (char c : stats.letters)
    {
        addLetter(all, c);
        addLetter(stats.word.find(c) != string::npos ? hits : misses, c);
    }

    // Окремий потік, щоб fixed/setprecision не залишилися на out
    int minutes = static_cast<int>(stats.seconds) / 60;
    ostringstream time;
    time << minutes << " хв " << fixed << setprecision(1) << stats.seconds - minutes * 60 << " с";

    out << "========== Статистика гри ==========\n"
        << "Результат:       " << stats.result << "\n"
        << "Час гри:         " << time.str() << "\n"
        << "Кількість спроб: " << stats.attempts << " (помилок: " << stats.mistakes
        << " з " << HangmanGame::MaxMistakes << ")\n"
        << "Шукане слово:    " << stats.word << "\n"
        << "Літери гравця:   " << orDash(all) << "\n"
        << "  вгадані:       " << orDash(hits) << "\n"
        << "  помилкові:     " << orDash(misses) << "\n"
        << "====================================\n";
    return out;
}
