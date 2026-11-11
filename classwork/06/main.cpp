#include <iostream>
#include "../../6_task/class.hpp"

int main() {
    const double history[10] = {10, 11, 12, 13, 14, 15, 16, 17, 18, 19};

    std::cout << "--- Default and initialization ---\n";
    TemperatureTracker empty;
    TemperatureTracker original("FACTORY1", 1, 25, history);
    empty.printTemperature();

    std::cout << "--- Copy construction ---\n";
    TemperatureTracker copy(original);
    copy.setCurrentTemperature(30);
    original.printTemperature();
    copy.printTemperature();

    std::cout << "--- Copy assignment ---\n";
    empty = original;
    empty.printTemperature();

    std::cout << "--- Normalization ---\n";
    empty.setCurrentTemperature(1500);
    empty.printTemperature();
    empty.printLast10Temperatures();
}
