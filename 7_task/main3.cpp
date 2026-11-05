#include <iostream>
#include "class.hpp"

int main() {
    std::cout << "--- Static values ---\n";
    std::cout << "count=" << TemperatureTracker<double>::getObjectCount() << '\n';
    std::cout << TemperatureTracker<double>::getClassName() << "\n\n";

    const double history[10] = {10, 11, 12, 13, 14, 15, 16, 17, 18, 19};

    std::cout << "--- First sensor ---\n";
    TemperatureTracker<double> firstSensor("FACTORY1", 1, 25, history);
    firstSensor.printTemperature();
    std::cout << "count=" << firstSensor.getObjectCount() << '\n';
    std::cout << firstSensor << '\n';

    std::cout << "\n--- Second sensor ---\n";
    TemperatureTracker<double> secondSensor{firstSensor};
    std::cout << secondSensor << '\n';
    secondSensor.setCurrentTemperature(22);
    firstSensor.setCurrentTemperature(11);
    secondSensor.printTemperature();
    std::cout << "first: " << firstSensor << '\n';
    std::cout << "second: " << secondSensor << '\n';

    {
        std::cout << "\n--- Inside {} ---\n";
        TemperatureTracker<double> secondSensor{firstSensor};
        std::cout << secondSensor << '\n';
        secondSensor.setCurrentTemperature(30);
        firstSensor.setCurrentTemperature(40);
        secondSensor.printTemperature();
        std::cout << "first: " << firstSensor << '\n';
        std::cout << "inner second: " << secondSensor << '\n';
        std::cout << "count=" << TemperatureTracker<double>::getObjectCount() << '\n';
    }

    std::cout << "\n--- Outside {} ---\n";
    secondSensor.printTemperature();
    std::cout << "first: " << firstSensor << '\n';
    std::cout << "outer second: " << secondSensor << '\n';
    std::cout << "count=" << TemperatureTracker<double>::getObjectCount() << '\n';

    return 0;
}
