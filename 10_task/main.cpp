#include <iostream>
#include <stdexcept>
#include "class.hpp"
#include "medical.hpp"
#include "wireless.hpp"

int main() {
    const double history[10] = {
        36.1, 36.2, 36.3, 36.4, 36.5,
        36.6, 36.7, 36.8, 36.9, 37.0
    };
    const double measured = 36.567;

    TemperatureTracker ordinary("ORD-1", 1, 36.5, history);
    MedicalThermometer medical("MED-1", 2, 36.5, history);
    WirelessThermometer wireless("WIRELESS-1", 3, 36.5, history);

    ordinary.setCurrentTemperature(measured);
    medical.setCurrentTemperature(measured);
    std::cout << "Input: " << measured << '\n';
    std::cout << "Ordinary: " << ordinary.getCurrentTemperature() << '\n';
    std::cout << "Medical: " << medical.getCurrentTemperature() << '\n';
    medical.beep();

    try {
        medical.setCurrentTemperature(35.0);
    } catch (const std::invalid_argument& error) {
        std::cout << "Medical thermometer rejected 35 C: " << error.what() << '\n';
    }

    wireless.setCurrentTemperature(measured);
    wireless.beep();
    wireless.send_T();
}
