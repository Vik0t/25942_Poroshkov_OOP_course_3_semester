#pragma once
#include <iostream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <limits>
#include "class.hpp"

class Manufacturer {
    std::string name;
public:
    Manufacturer();
    void calibrateSensor(TemperatureTracker& sensor, double measuredZero, int newId);
    void setMeasurements(TemperatureTracker& sensor, double rawTemperature,
                         const double (&history)[10]);
    void printSensorInfo(const TemperatureTracker& sensor) const;
    std::string getName() const;
    void setName(const std::string& newName);
    ~Manufacturer();
};
