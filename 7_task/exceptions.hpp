#pragma once

#include <stdexcept>

class InvalidTemperature : public std::invalid_argument {
public:
    explicit InvalidTemperature(const char* message)
        : std::invalid_argument(message) {}
};

class InvalidHistoryIndex : public std::out_of_range {
public:
    explicit InvalidHistoryIndex(const char* message)
        : std::out_of_range(message) {}
};
