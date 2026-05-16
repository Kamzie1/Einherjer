#pragma once
#include <exception>
#include <string>

namespace Einherjer::Core
{
    struct error : std::exception
    {
        std::string message;

        error() : message() {}
        error(const std::string &msg) : message(msg) {}
        ~error() noexcept {}

        const char *what() const noexcept
        {
            return message.c_str();
        }
    };
}