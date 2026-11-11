#include <iostream>
#include "add.hpp"
#include "modified_add.hpp"

int main() {
    int a, b;
    double x, y;
    std::cout << "Enter two int values and two double values: ";
    if (!(std::cin >> a >> b >> x >> y)) {
        std::cerr << "Invalid input\n";
        return 1;
    }
    std::cout << ordinary::add(a, b) << '\n';
    std::cout << modified::add(a, b) << '\n';
    std::cout << ordinary::add(x, y) << '\n';
    std::cout << modified::add(x, y) << '\n';
}
