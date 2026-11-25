#include "thermometer.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>

MedicalThermometer::MedicalThermometer(double temperature)
    : temperature(temperature) {
    if (!std::isfinite(temperature) || temperature < 36.0 || temperature > 42.0) {
        throw std::invalid_argument("Temperature must be between 36 and 42 C");
    }
}

double MedicalThermometer::getTemperature() const {
    return temperature;
}

void MedicalThermometer::show_temperature() const {
    std::cout << "Medical thermometer: " << getTemperature() << " C\n";
}

MedicalThermometerWithSignal::MedicalThermometerWithSignal(double temperature, int tone)
    : MedicalThermometer(temperature), tone(tone) {}

int MedicalThermometerWithSignal::getTone() const {
    return tone;
}

void MedicalThermometerWithSignal::show_temperature() const {
    std::cout << "With signal: " << getTemperature() << " C, " << tone << " Hz\n";
}

MedicalThermometerWithSignalAndDataTransfer::MedicalThermometerWithSignalAndDataTransfer(
    double temperature, int tone, const std::string& protocol
) : MedicalThermometerWithSignal(temperature, tone), protocol(protocol) {}

void MedicalThermometerWithSignalAndDataTransfer::show_temperature() const {
    std::cout << "With signal and data transfer: " << getTemperature() << " C, "
              << getTone() << " Hz, " << protocol << '\n';
}
