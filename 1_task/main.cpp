#include <iostream>
#include <string>
#include "add.hpp"
#include "modified_add.hpp"

int main() {
    int a, b;
    if (!(std::cin >> a >> b)) {
        std::cerr << "Invalid input\n";
        return 1;
    }
    std::cout << add(a, b) << std::endl;
    std::cout << modified_add(a, b) << std::endl;
}