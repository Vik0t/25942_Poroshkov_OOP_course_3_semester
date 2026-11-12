#include "weatherStation.hpp"
#include <iostream>

WeatherStation::WeatherStation(TemperatureTracker& first,
                               TemperatureTracker& second)
    : builtIn(), external1(first), external2(second) {}

void WeatherStation::printTemperatures() const {
    std::cout << "Built-in: " << builtIn.getCurrentTemperature() << '\n'
              << "External 1: " << external1.getCurrentTemperature() << '\n'
              << "External 2: " << external2.getCurrentTemperature() << '\n';
}
