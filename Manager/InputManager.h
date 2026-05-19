#pragma once
#include "Framework.h"

class InputManager
{
public:
    template <typename T>
    void GetInput(T& output)
    {
        while (!(std::cin >> output))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        int nextChar = std::cin.peek();
        while (nextChar == ' ' || nextChar == '\t')
        {
            std::cin.ignore();
            nextChar = std::cin.peek();
        }

        if (nextChar == '\n')
        {
            std::cin.ignore();
        }
    }

    template <>
    void GetInput<std::string>(std::string& output)
    {
        std::getline(std::cin >> std::ws, output);
    }
};

