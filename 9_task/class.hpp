#pragma once
#include <iostream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <limits>
#include "tuner.hpp"

class TemperatureTracker {
	const std::string factoryId;
	int id;
	double current_temperature;
    static int objectCount;
    double zeroOffset = 0.0;

   


    void normalizeTemperature();
	double* last_10_temperatures;

public:
    int getId() const;
    void setId(int newId);

    std::string getFactoryId() const;
    double getCurrentTemperature() const;
    double getLastTemperature(int index) const;

    friend void calibrateZero(TemperatureTracker& sensor, double measuredZero);
    friend void Tuner::calibrateZero(TemperatureTracker& sensor, double measuredZero);
    friend class Manufacturer;

    TemperatureTracker();
    TemperatureTracker(const TemperatureTracker& t);
    TemperatureTracker(const std::string& factoryId, int id, double current_temperature, const double(&history)[10]);
    TemperatureTracker& operator= (const TemperatureTracker& t);
    TemperatureTracker& operator=(TemperatureTracker&& other);
    TemperatureTracker(TemperatureTracker&& t);



    void setCurrentTemperature(double t);
    void printLast10Temperatures() const;
    void printTemperature() const;
    static int getObjectCount();

    ~TemperatureTracker();
};
