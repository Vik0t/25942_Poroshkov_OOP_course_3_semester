#include <iostream>
#include <limits>
#include "class.hpp"

int main() {
    std::cout << TemperatureTracker::getClassName()
              << " | count=" << TemperatureTracker::getObjectCount() << '\n';

    const double history[10]{};
    const TemperatureTracker original("FACTORY1", 1, 25.5, history);
    TemperatureTracker sensor(original);
    std::cout << "Original: " << original << '\n'
              << "Copy: " << sensor << '\n';

    while (true) {
        std::cout << "Enter id and current temperature: ";
        try {
            if (std::cin >> sensor) {
                std::cout << sensor << '\n';
                break;
            }
            if (std::cin.eof() || std::cin.bad()) {
                break;
            }
            std::cout << "Enter two numbers\n";
            std::cin.clear();
        } catch (const InvalidTemperature& error) {
            std::cout << "Error: " << error.what() << '\n';
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
