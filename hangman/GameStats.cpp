/*
  GameStats.cpp — снимок итога партии и его вывод.

  Теория:
  - Вложенный тернарный оператор в списке инициализации:
    game.isWon() ? "перемога" : game.isLost() ? "поразка" : "перервано"
    читается как цепочка if / else if / else (второй ?: — это ветка «иначе» первого). В список инициализации нельзя вставить
    if, а выражение — можно, поэтому здесь тернарный оператор уместен.
  - static у addLetter и orDash — внутреннее связывание (видны только в этом файле), как part() в Gallows.cpp.
  - Ссылка на одну из двух строк: addLetter(условие ? hits : misses, c). Оба варианта тернарного
    оператора — lvalue одного типа string, поэтому результат — тоже ссылка, и функция дописывает букву
    прямо в выбранную строку.
  - Форматирование чисел: fixed + setprecision(1) из <iomanip> — ровно одна цифра после точки (2.0, 13.4).
    Эти манипуляторы «липкие»: они остаются у потока до следующего изменения. Поэтому время форматируется
    в отдельном ostringstream, а не прямо в out (иначе fixed повлиял бы на всё, что напечатают после).
  - Целочисленное деление: static_cast<int>(seconds) / 60 — целые минуты (дробная часть отбрасывается),
    а секунды — остаток seconds - minutes * 60, уже с дробью.

  Как это работает:
  1. Перебираем буквы игрока в порядке ввода: каждая идёт в общий список all и, в зависимости от того,
     есть ли она в слове, в hits или misses (через запятую).
  2. Время раскладываем на минуты и секунды с одной цифрой после точки.
  3. Печатаем рамку со строками статистики; пустой список заменяется прочерком "-".
  При запуске с одинаковым --seed N и одинаковым вводом строка «Час гри» — единственная часть вывода
  программы, которая может меняться от запуска к запуску (реальное время партии). Без --seed меняется
  ещё и загаданное слово.
*/
#include "GameStats.h"
#include <iomanip>
#include <sstream>

using namespace std;

GameStats::GameStats(const HangmanGame& game, double seconds)
    : result(game.isWon() ? "перемога" : game.isLost() ? "поразка" : "перервано"),
      seconds(seconds), attempts(game.getAttempts()), mistakes(game.getMistakes()),
      word(game.getWord()), letters(game.getLetters())
{}

// Дописывает букву к списку через запятую: "a" -> "a, e"
static void addLetter(string& list, char letter)
{
    list += list.empty() ? string(1, letter) : string(", ") + letter;   // string(1, c) — строка из одного символа
}

// Пустой список показываем прочерком, чтобы строка статистики не была «голой»
static string orDash(const string& list)
{
    return list.empty() ? "-" : list;
}

ostream& operator<<(ostream& out, const GameStats& stats)
{
    // Все буквы игрока в порядке ввода, а также отдельно угаданные и ошибочные
    string all, hits, misses;
    for (char c : stats.letters)
    {
        addLetter(all, c);
        addLetter(stats.word.find(c) != string::npos ? hits : misses, c);   // дописываем в одну из двух строк
    }

    // Время: минуты и секунды с одной цифрой после точки. Отдельный ostringstream, чтобы fixed не «прилип» к out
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
