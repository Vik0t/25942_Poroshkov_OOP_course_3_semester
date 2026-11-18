#pragma once
#include <string>

#include "class.hpp"

class MedicalThermometer : public TemperatureTracker {
    static const double (&checkHistoryTemperature(const double (&history)[10]))[10];
    static double checkTemperature(double value);

public:
    MedicalThermometer(
        const std::string& factoryId,
        int id,
        double temperature,
        const double (&history)[10]
    );
    void beep() const;
    void setCurrentTemperature(double value) override;

};
