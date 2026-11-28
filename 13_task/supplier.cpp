#include "supplier.hpp"
#include <iostream>

void ThermometerSupplier::printOffer(unsigned count) const {
    std::unique_ptr<Thermometer> sample = createThermometer();
    sample->show_temperature();
    unsigned price = getPrice();
    std::cout << "Price: " << price << " RUB\n";
    std::cout << "Total for " << count << ": " << 1ULL * price * count << " RUB\n";
}

std::unique_ptr<Thermometer> MedicalSupplier::createThermometer() const {
    return std::make_unique<MedicalThermometer>(36.6);
}

unsigned MedicalSupplier::getPrice() const {
    return 350;
}

std::unique_ptr<Thermometer> SignalSupplier::createThermometer() const {
    return std::make_unique<MedicalThermometerWithSignal>(36.6, 880);
}

unsigned SignalSupplier::getPrice() const {
    return 600;
}

std::unique_ptr<Thermometer> DataTransferSupplier::createThermometer() const {
    return std::make_unique<MedicalThermometerWithSignalAndDataTransfer>(36.6, 880, "Bluetooth");
}

unsigned DataTransferSupplier::getPrice() const {
    return 1500;
}
