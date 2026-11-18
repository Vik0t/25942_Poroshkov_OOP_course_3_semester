#pragma once
#include <string>

#include "medical.hpp"

class WirelessThermometer final : private MedicalThermometer {
public:
    WirelessThermometer(
        const std::string& factoryId,
        int id,
        double temperature,
        const double (&history)[10]
    );
    using MedicalThermometer::beep;
    using MedicalThermometer::setCurrentTemperature;
    void send_T() const;
};
