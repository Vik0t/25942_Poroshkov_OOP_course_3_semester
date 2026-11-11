#include <iostream>
#include <stdexcept>
#include "add.hpp"

int main() {
    int a, b;
    if (!(std::cin >> a >> b)) {
        return 1;
    }
    try {
        std::cout << ordinary::add(a, b) << '\n';
        std::cout << modified::add(a, b) << '\n';
    } catch (const std::invalid_argument& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
