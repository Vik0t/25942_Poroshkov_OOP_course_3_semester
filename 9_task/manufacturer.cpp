#include <iostream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <limits>
#include <utility>
#include "manufacturer.hpp"

void calibrateZero(TemperatureTracker& sensor, double measuredZero) {
	sensor.zeroOffset = measuredZero;
}
	
Manufacturer::Manufacturer() : name("UNKNOWN") {}
Manufacturer::~Manufacturer() {}

std::string Manufacturer::getName() const {
	return name;
}

void Manufacturer::setName(const std::string& newName) {
	name = newName;
}

void Manufacturer::calibrateSensor(TemperatureTracker& sensor, double measuredZero, int newId) {
	sensor.zeroOffset = measuredZero;
	sensor.id = newId;
}

void Manufacturer::setMeasurements(TemperatureTracker& sensor, double rawTemperature,
                                   const double (&history)[10]) {
    sensor.setCurrentTemperature(rawTemperature);
    for (int i = 0; i < 10; ++i) {
        sensor.last_10_temperatures[i] = history[i];
    }
    sensor.normalizeTemperature();
}

void Manufacturer::printSensorInfo(const TemperatureTracker& sensor) const {
	std::cout << "Sensor Info:\n";
	std::cout << "Factory ID: " << sensor.getFactoryId() << "\n";
	std::cout << "Sensor ID: " << sensor.getId() << "\n";
	std::cout << "Current Temperature: " << sensor.getCurrentTemperature() << "\n";
	std::cout << "Last 10 Temperatures: ";
	for (int i = 0; i < 10; ++i) {
		try {
			std::cout << sensor.getLastTemperature(i) << " ";
		} catch (const std::logic_error& e) {
			std::cout << "[empty] ";
		}
	}
	std::cout << "\n";
}
