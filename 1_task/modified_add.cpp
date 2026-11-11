#include "modified_add.hpp"
#include <random>

int modified_add(int a, int b) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 1);
    std::uniform_int_distribution<int> extra(1, 10);
    return a + b + (dist(gen) == 1 ? extra(gen) : 0);
}