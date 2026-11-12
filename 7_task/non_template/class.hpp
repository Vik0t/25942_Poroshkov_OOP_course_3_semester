#pragma once
#include <iostream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <limits>
#include "../exceptions.hpp"

class TemperatureTracker {
	const std::string factoryId;
	int id;
	double current_temperature;
    static int objectCount;
    static unsigned long long nextId;
    const unsigned long long objectId;
    static const std::string className;

    static double normalizeTemperature(double value);
	double* last_10_temperatures;

public:
    int getId() const;
    void setId(int newId);

    std::string getFactoryId() const;
    double getCurrentTemperature() const;
    double getLastTemperature(int index) const;
    unsigned long long getObjectId() const;

    TemperatureTracker();
    TemperatureTracker(const TemperatureTracker& t);
    TemperatureTracker(const std::string& factoryId, int id, double current_temperature, const double(&history)[10]);
    TemperatureTracker& operator= (const TemperatureTracker& t);


    friend std::ostream& operator<<(std::ostream& os, const TemperatureTracker& t);

    friend std::istream& operator>>(std::istream& is, TemperatureTracker& t);

	bool operator<(const TemperatureTracker& other) const;

    static std::string getClassName();
    void setCurrentTemperature(double t);
    void printLast10Temperatures() const;
    void printTemperature() const;
    static int getObjectCount();

    ~TemperatureTracker();
};
