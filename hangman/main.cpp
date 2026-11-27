#define NOMINMAX
#include <windows.h>
#include <iostream>
#include <random>
#include <string>
#include "HangmanApp.h"

using namespace std;

int main(int argc, char* argv[])
{
    SetConsoleOutputCP(65001);   // UTF-8
    SetConsoleCP(65001);

    try
    {
        string mode = argc > 1 ? argv[1] : "";
        if (mode == "--encrypt" && argc == 4)
        {
            HangmanApp::encryptWords(argv[2], argv[3]);
            return 0;
        }

        unsigned seed = random_device{}();
        if (mode == "--seed" && argc == 3)
        {
            seed = static_cast<unsigned>(stoul(argv[2]));
        }
        else if (argc > 1)
        {
            cout << "Використання: Exam4.Hangman.exe [--seed N | --encrypt words.txt hangman_words.dat]" << endl;
            return 2;
        }

        HangmanApp app(seed);
        app.run();
    }
    catch (const exception& e)
    {
        cout << "Помилка: " << e.what() << endl;
        return 1;
    }
    return 0;
}
