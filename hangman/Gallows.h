#pragma once
#include <ostream>

// ASCII-малюнок шибениці для заданої кількості помилок
class Gallows
{
private:
    int mistakes;

public:
    explicit Gallows(int mistakes);

    friend std::ostream& operator<<(std::ostream& out, const Gallows& gallows);
};
