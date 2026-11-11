#include <iostream>
#include "../../2_task/add.hpp"
#include "../../3_task/modified_add.hpp"

namespace ordinary {
    template <typename Result, typename T>
    Result add(const T& a, const T& b) {
        return static_cast<Result>(a + b);
    }
}

int main() {
    std::cout << "ordinary int: " << ordinary::add(2, 3) << '\n';
    std::cout << "modified int: " << modified::add(2, 3) << '\n';
    std::cout << "int -> double: " << ordinary::add<double>(2, 3)
              << " / " << modified::add<double>(2, 3) << '\n';
    std::cout << "int -> float: " << ordinary::add<float>(2, 3)
              << " / " << modified::add<float>(2, 3) << '\n';
    std::cout << "double -> int: " << ordinary::add<int>(2.5, 3.75)
              << " / " << modified::add<int>(2.5, 3.75) << '\n';
}
