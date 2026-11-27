#pragma once
#include <string>
#include "ICipher.h"

// XOR із ключем, що повторюється по колу. Не криптозахист: ключ зберігається в програмі
class XorCipher : public ICipher
{
private:
    std::string key;

    std::string apply(const std::string& data) const;

public:
    explicit XorCipher(const std::string& key);

    std::string encrypt(const std::string& text) const override;
    std::string decrypt(const std::string& data) const override;
};
