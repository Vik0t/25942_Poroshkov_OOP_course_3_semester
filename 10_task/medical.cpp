#include <iostream>
#include <stdexcept>
#include <cmath>
#include "medical.hpp"

MedicalThermometer::MedicalThermometer(
    const std::string& factoryId,
    int id,
    double temperature,
    const double (&history)[10]
)
    : TemperatureTracker(factoryId, id, checkTemperature(temperature),
                         checkHistoryTemperature(history), 100.0) {}

void MedicalThermometer::beep() const {
    std::cout << "Measurement completed: beep!\n";
}

double MedicalThermometer::checkTemperature(double value) {
    if (!std::isfinite(value) || value < 36.0 || value > 42.0) {
        throw std::invalid_argument("Invalid temperature value");
    }
    return value;
}

const double (&MedicalThermometer::checkHistoryTemperature(const double (&history)[10]))[10] {
    for (double temp : history) {
        checkTemperature(temp);
    }
    return history;
}

void MedicalThermometer::setCurrentTemperature(double value) {
    TemperatureTracker::setCurrentTemperature(checkTemperature(value));
}
