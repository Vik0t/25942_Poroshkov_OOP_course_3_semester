#include "thermometer.hpp"

#include <iostream>

int main() {
    const MedicalThermometer medical(36.6);
    const MedicalThermometerWithSignal withSignal(37.1, 880);
    const MedicalThermometerWithSignalAndDataTransfer withDataTransfer(38.0, 1000, "Wi-Fi");

    std::cout << "--- Polymorphic calls through base pointers ---\n";
    const Thermometer* thermometers[] = {&medical, &withSignal, &withDataTransfer};
    for (const Thermometer* thermometer : thermometers) {
        thermometer->show_temperature();
    }

    std::cout << "\n--- Copies by value (object slicing) ---\n";
    const MedicalThermometer copies[] = {medical, withSignal, withDataTransfer};
    for (const MedicalThermometer& thermometer : copies) {
        thermometer.show_temperature();
    }
}
