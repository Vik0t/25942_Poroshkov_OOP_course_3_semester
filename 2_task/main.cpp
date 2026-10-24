#include <iostream>
#include <string>
#include "add.hpp"
#include "modified_add.hpp"

int main() {
    double a, b;
    std::cin >> a >> b;
    std::cout << add<int>(a, b) << std::endl;
    std::cout << modified_add<double>(a, b) << std::endl;
    std::cout << extended_add<double>(a, b) << std::endl;

    std::cout << extended_modified_add<int>(a, b) << std::endl;
}