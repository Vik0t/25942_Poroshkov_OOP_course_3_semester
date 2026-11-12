#pragma once
#include <iostream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <limits>
class TemperatureTracker;

class Tuner {
public:
    void calibrateZero(TemperatureTracker& sensor, double measuredZero);
};