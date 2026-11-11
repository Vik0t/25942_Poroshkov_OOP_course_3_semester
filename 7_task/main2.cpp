#include <iostream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <limits>
#include <vector>
#include <list>
#include <set>
#include "class.hpp"

const double history[10] = {
    10, 11, 12, 13, 14, 15, 16, 17, 18, 19
};

int main() {
    {
        std::cout << "\n--- VECTOR ---\n";

        std::vector<TemperatureTracker<double>> sensors;
        sensors.reserve(4);

        for (int i = 0; i < 4; ++i) {
            sensors.emplace_back(
                "FACTORY-" + std::to_string(i),
                i,
                20.0 + i,
                history
            );

            std::cout << "size=" << sensors.size()
                      << " | count=" << TemperatureTracker<double>::getObjectCount()
                      << '\n';
        }
    }
    std::cout << "After container: count="
              << TemperatureTracker<double>::getObjectCount() << '\n';

    {
        std::cout << "\n--- LIST ---\n";

        std::list<TemperatureTracker<double>> sensors;

        for (int i = 0; i < 4; ++i) {
            sensors.emplace_back(
                "FACTORY-" + std::to_string(i),
                i,
                20.0 + i,
                history
            );
        }

        std::cout << "size=" << sensors.size()
                  << " | count=" << TemperatureTracker<double>::getObjectCount()
                  << '\n';
    }
    std::cout << "After container: count="
              << TemperatureTracker<double>::getObjectCount() << '\n';

    {
        std::cout << "\n--- SET ---\n";

        std::set<TemperatureTracker<double>> sensors;

        for (int i = 0; i < 4; ++i) {
            sensors.emplace(
                "FACTORY-" + std::to_string(i),
                i,
                20.0 + i,
                history
            );
        }

        for (const TemperatureTracker<double>& sensor : sensors) {
            std::cout << sensor << '\n';
        }

        std::cout << "size=" << sensors.size()
                  << " | count=" << TemperatureTracker<double>::getObjectCount()
                  << '\n';
    }
    std::cout << "After container: count="
              << TemperatureTracker<double>::getObjectCount() << '\n';

}
