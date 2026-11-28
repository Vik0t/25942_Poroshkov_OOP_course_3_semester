#pragma once

#include "thermometer.hpp"
#include <memory>

class ThermometerSupplier {
public:
    virtual ~ThermometerSupplier() = default;
    virtual std::unique_ptr<Thermometer> createThermometer() const = 0;
    virtual unsigned getPrice() const = 0;
    void printOffer(unsigned count) const;
};

class MedicalSupplier : public ThermometerSupplier {
public:
    std::unique_ptr<Thermometer> createThermometer() const override;
    unsigned getPrice() const override;
};

class SignalSupplier : public ThermometerSupplier {
public:
    std::unique_ptr<Thermometer> createThermometer() const override;
    unsigned getPrice() const override;
};

class DataTransferSupplier : public ThermometerSupplier {
public:
    std::unique_ptr<Thermometer> createThermometer() const override;
    unsigned getPrice() const override;
};
