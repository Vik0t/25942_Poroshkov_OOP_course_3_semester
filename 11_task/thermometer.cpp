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

MedicalThermometerWithSignal::MedicalThermometerWithSignal(
    double temperature, int tone
) : MedicalThermometer(temperature), tone(tone) {}

void MedicalThermometerWithSignal::beep() const {
    std::cout << "Beep at " << tone << " Hz\n";
}

MedicalThermometerWithDataTransfer::MedicalThermometerWithDataTransfer(
    double temperature, const std::string& protocol
) : MedicalThermometer(temperature), protocol(protocol) {}

void MedicalThermometerWithDataTransfer::showProtocol() const {
    std::cout << "Protocol: " << protocol << '\n';
}

MedicalThermometerWithSignalAndDataTransfer::MedicalThermometerWithSignalAndDataTransfer(
    double temperature, int tone, const std::string& protocol
) : MedicalThermometer(temperature),
    MedicalThermometerWithSignal(temperature, tone),
    MedicalThermometerWithDataTransfer(temperature, protocol) {}
