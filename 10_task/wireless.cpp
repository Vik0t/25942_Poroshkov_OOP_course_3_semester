#include <iostream>
#include "wireless.hpp"

WirelessThermometer::WirelessThermometer(
    const std::string& factoryId,
    int id,
    double temperature,
    const double (&history)[10]
)
    : MedicalThermometer(factoryId, id, temperature, history) {}

void WirelessThermometer::send_T() const {
    std::cout << "Temperature sent: " << getCurrentTemperature() << " C\n";
}


