#include <iostream>
#include <utility>
#include "../../8_task/class.hpp"

int main() {
    const double history[10] = {10, 11, 12, 13, 14, 15, 16, 17, 18, 19};
    TemperatureTracker original("FACTORY1", 1, 25, history);

    std::cout << "--- Copy constructor ---\n";
    TemperatureTracker copied{original};
    copied.setCurrentTemperature(30);
    std::cout << "Original: ";
    original.printTemperature();

    std::cout << "--- Copy assignment ---\n";
    TemperatureTracker target;
    target = original;
    target.printTemperature();

    std::cout << "--- Move constructor ---\n";
    TemperatureTracker moved{std::move(original)};
    std::cout << "Original: ";
    original.printLast10Temperatures();
    std::cout << "Moved: ";
    moved.printTemperature();

    std::cout << "--- Move assignment ---\n";
    target = std::move(moved);
    std::cout << "Moved: ";
    moved.printLast10Temperatures();
    std::cout << "Target: ";
    target.printLast10Temperatures();
}
