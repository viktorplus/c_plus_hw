/*
  HangmanApp.cpp — меню, ход партии, поиск файла слов, режим шифрования.

  Теория:
  - #define NOMINMAX перед <windows.h>: заголовок Windows определяет макросы min и max, которые ломают
    std::min/std::max и numeric_limits<...>::max(). NOMINMAX отключает эти макросы. <windows.h> нужен
    ради GetModuleFileNameW и MAX_PATH, поэтому программа собирается только под Windows.
  - Временный объект в списке инициализации: XorCipher(CipherKey) создаётся прямо в аргументе
    loadEncrypted и привязывается к параметру const ICipher&. Временный объект живёт до конца полного
    выражения — этого хватает, потому что WordList не сохраняет ссылку на шифр, а только пользуется ею.
  - std::filesystem: exists(путь) — есть ли файл; parent_path() — папка; оператор / склеивает части
    пути с правильным разделителем. GetModuleFileNameW возвращает полный путь к exe в «широких» символах
    (wchar_t, UTF-16 — родная кодировка Windows API), его длина — возвращаемое значение.
  - getline(cin, line) читает строку целиком и возвращает поток; в условии if поток превращается в bool:
    false — конец ввода (Ctrl+Z в консоли или конец перенаправленного файла).
  - Обрезка краёв find_first_not_of / find_last_not_of по набору " \t\r": '\r' в наборе — страховка:
    cin в MSVC открыт в текстовом режиме, и CRT сам превращает \r\n в \n ещё до getline.
  - std::chrono::steady_clock — монотонные часы: они не прыгают, если поменять системное время, поэтому
    подходят для измерения длительности. Разность двух моментов, сохранённая в duration<double>,
    — секунды с дробной частью; count() отдаёт само число.
  - switch по enum class: case GuessResult::Hit и т.д.; break после каждой ветки, чтобы не «провалиться»
    в следующую.
  - static у spaced() — внутреннее связывание, функция видна только в этом файле.

  Как это работает:
  - run(): заголовок и число слов, затем цикл меню: 1 — playGame(), 2 — showRules(), 0 — «До побачення!»;
    другой ввод — подсказка. Конец ввода в меню — тихий выход; конец ввода в партии — playGame вернёт
    false, и run() тоже завершится.
  - playGame(): новая HangmanGame со случайным словом, засекаем время; пока игра не окончена — рисуем
    виселицу, слово с пробелами, ошибки и названные буквы, читаем букву, печатаем реакцию на guess().
    Ввод длиннее одного байта («ab», кириллическая буква) отклоняется без попытки. После цикла — итог
    (победа, поражение или «гру перервано») и GameStats.
  - encryptWords(): words.txt -> WordList -> зашифрованный файл, затем сразу читает его обратно
    и печатает, сколько слов записано и сколько прочитано.
*/
#define NOMINMAX
#include <windows.h>
#include "HangmanApp.h"
#include <chrono>
#include <iostream>
#include "Gallows.h"
#include "GameStats.h"
#include "HangmanGame.h"
#include "XorCipher.h"

using namespace std;

// Слабое место: ключ шифра записан прямо в исходнике (и попадает в exe открытым текстом). Для учебного
// XOR это осознанное решение (см. XorCipher.h), но любой, у кого есть программа, может расшифровать словарь.
const string HangmanApp::CipherKey = "Shybenytsia";

HangmanApp::HangmanApp(unsigned seed)
    : words(WordList::loadEncrypted(locateWordsFile(), XorCipher(CipherKey))), rng(seed)   // временный XorCipher живёт до конца этого выражения
{}

// Сначала текущая папка (запуск из Visual Studio: рабочая папка = папка проекта),
// затем папка exe (запуск x64\Debug\Exam4.Hangman.exe из любого места)
filesystem::path HangmanApp::locateWordsFile()
{
    if (filesystem::exists(WordsFile))   // относительный путь — относительно текущей рабочей папки
    {
        return WordsFile;
    }
    // Слабое место: буфер фиксированной длины MAX_PATH (260 символов). Если путь к exe длиннее,
    // GetModuleFileNameW обрежет его, и файл рядом с exe не найдётся. Возврат 0 (ошибка вызова)
    // тоже не проверяется — тогда путь будет пустым, а программа сообщит, что файла нет.
    wchar_t exePath[MAX_PATH];
    DWORD length = GetModuleFileNameW(nullptr, exePath, MAX_PATH);   // nullptr — путь к exe текущего процесса
    filesystem::path besideExe = filesystem::path(wstring(exePath, length)).parent_path() / WordsFile;
    if (filesystem::exists(besideExe))
    {
        return besideExe;
    }
    throw WordFileError(string("Файл ") + WordsFile + " не знайдено ні в поточній папці, ні поруч з exe. "
                        "Створіть його командою: Exam4.Hangman.exe --encrypt words.txt " + WordsFile);   // два литерала подряд склеиваются компилятором
}

// Читает строку целиком и обрезает пробелы по краям. false — конец ввода (EOF)
bool HangmanApp::readLine(const string& prompt, string& line)
{
    cout << prompt;
    if (!getline(cin, line))
    {
        cout << endl;   // перевод строки после подсказки, чтобы следующий вывод начался с новой строки
        return false;
    }
    size_t first = line.find_first_not_of(" \t\r");
    size_t last = line.find_last_not_of(" \t\r");
    line = first == string::npos ? "" : line.substr(first, last - first + 1);   // строка из одних пробелов -> пустая
    return true;
}

// Слово с пробелами между буквами, чтобы подчёркивания не сливались: "_a__" -> "_ a _ _"
static string spaced(const string& text)
{
    string result;
    for (char c : text)
    {
        if (!result.empty())
        {
            result += ' ';
        }
        result += c;
    }
    return result;
}

void HangmanApp::run()
{
    cout << "======= Гра «Шибениця» =======" << endl;
    cout << "Слів у словнику: " << words.size() << endl;
    while (true)
    {
        cout << endl << "1. Нова гра" << endl << "2. Правила гри" << endl << "0. Вихід" << endl;
        string choice;
        if (!readLine("Ваш вибір: ", choice))
        {
            return;                              // EOF в меню — тихо завершаем
        }
        if (choice == "1")
        {
            if (!playGame())
            {
                return;                          // ввод закончился посреди партии — дальше читать нечего
            }
        }
        else if (choice == "2")
        {
            showRules();
        }
        else if (choice == "0")
        {
            cout << "До побачення!" << endl;
            return;
        }
        else
        {
            cout << "Немає такого пункту. Введіть 1, 2 або 0." << endl;
        }
    }
}

bool HangmanApp::playGame()
{
    HangmanGame game(words.pickRandom(rng));     // rng продвигается: следующая партия получит другое случайное слово
    auto start = chrono::steady_clock::now();    // steady_clock не прыгает, если поменяют системное время
    bool inputEnded = false;

    cout << endl << "Комп'ютер загадав слово з " << game.getWord().size() << " літер." << endl;
    while (!game.isOver())
    {
        cout << endl << Gallows(game.getMistakes())
             << "Слово: " << spaced(game.getHidden()) << endl
             << "Помилок: " << game.getMistakes() << " з " << HangmanGame::MaxMistakes
             << " | Літери: " << spaced(game.getLetters()) << endl;

        string input;
        if (!readLine("Ваша літера: ", input))
        {
            inputEnded = true;
            break;                               // выходим из цикла, но итог и статистику всё равно печатаем
        }
        if (input.size() != 1)                   // кириллическая буква в UTF-8 — это 2 байта, сюда же и "ab"
        {
            cout << "Введіть одну латинську літеру (a-z)." << endl;
            continue;
        }
        switch (game.guess(input[0]))
        {
        case GuessResult::Hit:      cout << "Є така літера!" << endl; break;
        case GuessResult::Miss:     cout << "Такої літери немає." << endl; break;
        case GuessResult::Repeated: cout << "Цю літеру ви вже називали, спроба не рахується." << endl; break;
        case GuessResult::Invalid:  cout << "Введіть одну латинську літеру (a-z)." << endl; break;
        }
    }
    chrono::duration<double> elapsed = chrono::steady_clock::now() - start;   // длительность партии в секундах

    cout << endl;
    if (game.isWon())
    {
        cout << "Слово: " << spaced(game.getHidden()) << endl << "Перемога! Ви вгадали слово." << endl;
    }
    else if (game.isLost())
    {
        cout << Gallows(game.getMistakes()) << "Поразка! Шибениця збудована." << endl;
    }
    else
    {
        cout << "Введення закінчилося, гру перервано." << endl;   // ни победы, ни поражения: вышли по EOF
    }
    cout << GameStats(game, elapsed.count());
    return !inputEnded;
}

void HangmanApp::showRules() const
{
    cout << endl
         << "Правила гри «Шибениця»:" << endl
         << "- комп'ютер загадує англійське слово, ви бачите лише його довжину (_ _ _ _);" << endl
         << "- за хід називаєте одну латинську літеру; якщо вона є у слові, відкриваються всі її входження;" << endl
         << "- якщо літери немає, на шибениці з'являється ще одна частина фігури;" << endl
         << "- " << HangmanGame::MaxMistakes << " помилок — фігура готова, ви програли; відкрили всі літери — виграли;" << endl
         << "- повторна літера і некоректне введення спробою не вважаються." << endl;
}

void HangmanApp::encryptWords(const filesystem::path& plainFile, const filesystem::path& encryptedFile)
{
    XorCipher cipher(CipherKey);
    WordList list = WordList::loadPlain(plainFile);
    list.saveEncrypted(encryptedFile, cipher);

    // Сразу проверяем, что записанный файл читается обратно
    WordList check = WordList::loadEncrypted(encryptedFile, cipher);
    cout << "Зашифровано слів: " << list.size() << " -> " << encryptedFile.filename().string()
         << " (перевірка читання: прочитано слів " << check.size() << ")" << endl;
}
