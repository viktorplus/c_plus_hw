#include "XorCipher.h"
#include <stdexcept>

using namespace std;

XorCipher::XorCipher(const string& key) : key(key)
{
    if (key.empty())   // інакше в apply() буде i % 0
    {
        throw invalid_argument("Ключ шифру не може бути порожнім");
    }
}

// XOR симетричний: та сама операція і шифрує, і розшифровує
string XorCipher::apply(const string& data) const
{
    string result = data;
    for (size_t i = 0; i < result.size(); i++)
    {
        result[i] = static_cast<char>(result[i] ^ key[i % key.size()]);
    }
    return result;
}

string XorCipher::encrypt(const string& text) const
{
    return apply(text);
}

string XorCipher::decrypt(const string& data) const
{
    return apply(data);
}
