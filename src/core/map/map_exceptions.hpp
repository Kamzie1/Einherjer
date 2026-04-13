#pragma once
#include "../exceptions.hpp"

namespace Core
{
    struct incorrectLocation : error
    {
        incorrectLocation(const std::string &message) : error(message) {}
    };
}