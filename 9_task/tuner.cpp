#include "tuner.hpp"
#include "class.hpp"


void Tuner::calibrateZero(TemperatureTracker& sensor, double measuredZero) {
    sensor.zeroOffset = measuredZero;
}