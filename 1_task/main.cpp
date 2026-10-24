#include <iostream>
#include <string>
#include "add.hpp"
#include "modified_add.hpp"

int main() {
    int a, b;
    std::cin >> a >> b;
    std::cout << add(a, b) << std::endl;
    std::cout << modified_add(a, b) << std::endl;
}