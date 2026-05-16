#pragma once
#include "../exceptions.hpp"

namespace Einherjer::Core
{
    struct incorrectLocation : error
    {
        incorrectLocation(const std::string &message) : error(message) {}
    };
}