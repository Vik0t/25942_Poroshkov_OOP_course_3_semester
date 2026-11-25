#pragma once

#include <string>

class Thermometer {
public:
    virtual ~Thermometer() = default;

    virtual void show_temperature() const = 0;
};

class MedicalThermometer : public Thermometer {
public:
    explicit MedicalThermometer(double temperature);

    void show_temperature() const override;

protected:
    double getTemperature() const;

private:
    double temperature;
};

class MedicalThermometerWithSignal : public MedicalThermometer {
public:
    MedicalThermometerWithSignal(double temperature, int tone);

    void show_temperature() const override;

protected:
    int getTone() const;

private:
    int tone;
};

class MedicalThermometerWithSignalAndDataTransfer : public MedicalThermometerWithSignal {
public:
    MedicalThermometerWithSignalAndDataTransfer(
        double temperature, int tone, const std::string& protocol
    );

    void show_temperature() const override;

private:
    std::string protocol;
};
