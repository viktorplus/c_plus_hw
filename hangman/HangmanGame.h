#pragma once
/*
  HangmanGame — правила одной партии «Виселицы»: загаданное слово, открытые буквы, ошибки.

  Роль в архитектуре:
  - Слой модели: только данные и правила, никакого cout/cin. Поэтому класс легко проверить отдельно
    и можно было бы подключить к другому интерфейсу (окну, сайту) без изменений.
  - HangmanApp::playGame создаёт объект на каждую партию, передаёт ему буквы игрока и печатает
    результат; Gallows рисует виселицу по getMistakes(); GameStats снимает итог партии.

  Теория:
  - enum class (перечисление с областью видимости, C++11): значения пишутся с префиксом
    GuessResult::Hit, не сравниваются с int и не смешиваются со значениями других перечислений.
    Метод guess возвращает не bool, а одно из четырёх значений — вызывающий код различает все случаи
    через switch.
  - Инкапсуляция: поля private, изменить состояние можно только через guess(). Значит, инварианты
    (hidden той же длины, что word; letters без повторов) не нарушит никакой внешний код.
  - const-методы (isWon, getWord...) обещают не менять объект; их можно вызывать через
    const HangmanGame& — так делает GameStats.
  - Геттеры возвращают const std::string& — ссылку на поле без копирования; изменить поле через неё нельзя.
  - static constexpr int MaxMistakes: одна константа на весь класс (static), известная при компиляции
    (constexpr), определена прямо в заголовке. Обращение — HangmanGame::MaxMistakes, без объекта.
  - explicit у конструктора: строку нельзя неявно превратить в игру.

  Как это работает:
  - Конструктор: word — слово, hidden — столько же символов '_', mistakes = 0, letters пусто.
  - guess(letter): Invalid (не латиница) и Repeated (уже была) ничего не меняют; новая буква
    дописывается в letters, затем Miss (+1 ошибка) или Hit (открываются все её вхождения в hidden).
  - Победа — в hidden не осталось '_'; поражение — mistakes достигло MaxMistakes.
*/
#include <string>

// Чем закончилась одна попытка
enum class GuessResult
{
    Hit,        // буква есть в слове
    Miss,       // буквы нет: +1 ошибка
    Repeated,   // эту букву уже называли: попытка не считается
    Invalid     // не латинская буква: попытка не считается
};

// Правила игры без ввода и вывода: загаданное слово, открытые буквы, ошибки.
// Идея полей — из практики 28/3 (word, hidden, usedLetters)
class HangmanGame
{
private:
    std::string word;      // загаданное слово
    std::string hidden;    // что видит игрок: '_' на месте неоткрытых букв
    std::string letters;   // буквы игрока в порядке ввода, без повторов
    int mistakes;

public:
    static constexpr int MaxMistakes = 6;   // столько частей у фигуры на виселице

    explicit HangmanGame(const std::string& word);

    GuessResult guess(char letter);   // единственный метод, который меняет состояние партии

    bool isWon() const;
    bool isLost() const;
    bool isOver() const;   // isWon() || isLost()

    const std::string& getWord() const;
    const std::string& getHidden() const;
    const std::string& getLetters() const;
    int getMistakes() const;
    int getAttempts() const;   // число разных латинских букв, которые назвал игрок
};
