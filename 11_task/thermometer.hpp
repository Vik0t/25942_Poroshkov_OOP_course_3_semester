#pragma once

#include <string>

class MedicalThermometer {
public:
    explicit MedicalThermometer(double temperature);
    double getTemperature() const;

private:
    double temperature;
};

class MedicalThermometerWithSignal : virtual public MedicalThermometer {
public:
    MedicalThermometerWithSignal(double temperature, int tone);
    void beep() const;

private:
    int tone;
};

class MedicalThermometerWithDataTransfer : virtual public MedicalThermometer {
public:
    MedicalThermometerWithDataTransfer(double temperature, const std::string& protocol);
    void showProtocol() const;

private:
    std::string protocol;
};

class MedicalThermometerWithSignalAndDataTransfer
    : public MedicalThermometerWithSignal, public MedicalThermometerWithDataTransfer {
public:
    MedicalThermometerWithSignalAndDataTransfer(
        double temperature, int tone, const std::string& protocol
    );
};
