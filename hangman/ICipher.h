#pragma once
#include <string>

class ICipher
{
public:
    virtual ~ICipher() = default;

    virtual std::string encrypt(const std::string& text) const = 0;
    virtual std::string decrypt(const std::string& data) const = 0;
};
