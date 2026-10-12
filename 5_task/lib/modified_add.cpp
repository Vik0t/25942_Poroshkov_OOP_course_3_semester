#include "modified_add.hpp"
#include <random>

namespace modified {
int add(int a, int b) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 1);
    int apply = dist(gen);
    std::uniform_int_distribution<> dist2(1, a+b);
    return a + b + dist2(gen) * apply;
}
}