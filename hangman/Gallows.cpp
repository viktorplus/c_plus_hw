#include "Gallows.h"

using namespace std;

Gallows::Gallows(int mistakes) : mistakes(mistakes)
{}

static char part(int mistakes, int needed, char symbol)
{
    return mistakes >= needed ? symbol : ' ';
}

//   +---+      1 — голова, 2 — тулуб, 3 і 4 — руки, 5 і 6 — ноги
//   |   |
//   O   |
//  /|\  |
//  / \  |
//       |
// =========
ostream& operator<<(ostream& out, const Gallows& gallows)
{
    int m = gallows.mistakes;
    out << "  +---+\n"
        << "  |   |\n"
        << "  " << part(m, 1, 'O') << "   |\n"
        << " " << part(m, 3, '/') << part(m, 2, '|') << part(m, 4, '\\') << "  |\n"
        << " " << part(m, 5, '/') << ' ' << part(m, 6, '\\') << "  |\n"
        << "      |\n"
        << "=========\n";
    return out;
}
