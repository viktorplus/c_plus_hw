/*
  XorCipher.cpp — реализация XOR-шифра.

  Теория:
  - Список инициализации ": key(key)": поле инициализируется до входа в тело конструктора. Имя
    параметра совпадает с именем поля — внутри скобок key(...) слева поле, справа параметр; это
    допустимо и часто встречается. А вот в теле конструктора имя key означает уже ПАРАМЕТР (он
    перекрывает поле), поэтому проверка key.empty() смотрит на параметр — здесь это одно и то же значение.
  - Исключение из конструктора: если ключ пустой, объект так и не будет создан. Это гарантирует, что
    любой существующий XorCipher имеет непустой ключ, и в apply() деление key.size() на ноль
    (i % 0) невозможно. std::invalid_argument — стандартное исключение для «неверный аргумент».
  - static_cast<char>(a ^ b): операнды char при вычислении ^ повышаются до int, результат приводится
    обратно к char явно, чтобы не было предупреждения о сужении типа.
  - string result = data; — копия входной строки, которую затем меняем побайтно. Строка в C++ хранит
    любые байты, в том числе '\0' и '\n', поэтому зашифрованные данные спокойно лежат в std::string.

  Как это работает:
  - apply: для каждого байта i: result[i] = data[i] ^ key[i % длина ключа]. Длина не меняется.
  - encrypt и decrypt — просто apply: благодаря (a ^ k) ^ k == a расшифровка повторяет шифрование.
*/
#include "XorCipher.h"
#include <stdexcept>

using namespace std;

XorCipher::XorCipher(const string& key) : key(key)
{
    if (key.empty())   // пустой ключ: в apply() было бы i % 0 — деление на ноль
    {
        throw invalid_argument("Ключ шифру не може бути порожнім");
    }
}

string XorCipher::apply(const string& data) const
{
    string result = data;
    for (size_t i = 0; i < result.size(); i++)
    {
        result[i] = static_cast<char>(result[i] ^ key[i % key.size()]);   // (a ^ k) ^ k == a; ключ идёт по кругу
    }
    return result;
}

string XorCipher::encrypt(const string& text) const
{
    return apply(text);
}

string XorCipher::decrypt(const string& data) const
{
    return apply(data);   // та же операция, что и encrypt
}
