#include <iostream>
#include "class.hpp"

int main() {
    const double history[10] = {10, 11, 12, 13, 14, 15, 16, 17, 18, 19};
    std::cout << TemperatureTracker::getClassName()
              << " | count=" << TemperatureTracker::getObjectCount() << '\n';

    const TemperatureTracker first("FACTORY1", 1, 25, history);
    std::cout << "Factory: " << first.getFactoryId()
              << " | temperature: " << first.getCurrentTemperature() << '\n';

    TemperatureTracker second(first);
    std::cout << "Source ID: " << first.getObjectId()
              << " | copy ID: " << second.getObjectId() << '\n';

    {
        TemperatureTracker third("FACTORY2", 2, 40, history);
        second = third;
        std::cout << "After assignment: " << second << '\n';
    }
    std::cout << "After block: count=" << TemperatureTracker::getObjectCount() << '\n';
}
