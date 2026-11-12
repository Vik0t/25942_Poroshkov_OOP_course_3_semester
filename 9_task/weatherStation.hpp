#pragma once
#include "class.hpp"

class WeatherStation {
    TemperatureTracker builtIn;      // Композиция: свой датчик.
    TemperatureTracker& external1;   // Агрегация: чужой датчик.
    TemperatureTracker& external2;   // Агрегация: чужой датчик.

public:
    WeatherStation(TemperatureTracker& first, TemperatureTracker& second);
    void printTemperatures() const;
};
