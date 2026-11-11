#include "add.hpp"
#include <random>
#include <stdexcept>

int ordinary::add(int a, int b) {
    return a + b;
}

int modified::add(int a, int b) {
    const int sum = a + b;
    if (sum < 1) {
        throw std::invalid_argument("The sum must be at least 1");
    }

    static std::mt19937 generator(std::random_device{}());
    std::uniform_int_distribution<int> chance(0, 1);
    std::uniform_int_distribution<int> extra(1, sum);
    return sum + (chance(generator) == 1 ? extra(generator) : 0);
}
