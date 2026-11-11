#include <iostream>
#include <random>

namespace by_reference {
    int add(int& a, const int& b) {
        a += b;
        return a;
    }
}

namespace ordinary {
    int add(const int& a, const int& b) {
        return a + b;
    }

    double add(const double& a, const double& b) {
        return a + b;
    }
}

namespace modified {
    std::mt19937 generator(std::random_device{}());

    int add(const int& a, const int& b) {
        std::uniform_int_distribution<int> chance(0, 1);
        std::uniform_int_distribution<int> extra(1, 10);
        return a + b + (chance(generator) == 1 ? extra(generator) : 0);
    }

    double add(const double& a, const double& b) {
        std::uniform_int_distribution<int> chance(0, 1);
        std::uniform_real_distribution<double> extra(1.0, 10.0);
        return a + b + (chance(generator) == 1 ? extra(generator) : 0.0);
    }
}

int main() {
    int a = 2;
    const int b = 3;
    std::cout << "By reference: " << by_reference::add(a, b) << '\n';
    std::cout << "a after the call: " << a << '\n';
    std::cout << "Ordinary int: " << ordinary::add(a, b) << '\n';
    std::cout << "Modified int: " << modified::add(a, b) << '\n';
    std::cout << "Ordinary double: " << ordinary::add(2.5, 3.75) << '\n';
    std::cout << "Modified double: " << modified::add(2.5, 3.75) << '\n';
}
