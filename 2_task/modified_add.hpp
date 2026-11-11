#pragma once
#include <random>

namespace modified {
    template <typename T>
    T add(const T& a, const T& b) {
        static std::mt19937 generator(std::random_device{}());
        std::uniform_int_distribution<int> chance(0, 1);
        std::uniform_int_distribution<int> extra(1, 10);
        return a + b + (chance(generator) == 1 ? extra(generator) : 0);
    }
}
