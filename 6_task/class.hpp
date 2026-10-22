#include <iostream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <limits>
#include <gtest/gtest.h>

class TemperatureTracker {
	const std::string factoryId;
	int id;
	double current_temperature;


    void normalizeTemperature();
	double* last_10_temperatures;

public:

    int getId() const;
    void setId(int newId);

    std::string getFactoryId() const;
    double getCurrentTemperature() const;
    double getLastTemperature(int index) const;



    TemperatureTracker() : factoryId("UNKNOWN"), id(0), current_temperature(0), last_10_temperatures(new double[10]{});
    TemperatureTracker(const TemperatureTracker& t) : factoryId(t.factoryId), last_10_temperatures(new double[10]{});
    TemperatureTracker(const std::string& factoryId, int id, double current_temperature, const double(&history)[10]) :
        factoryId(factoryId.empty() ? "UNKNOWN" : factoryId), id(id), current_temperature(current_temperature), last_10_temperatures(new double[10]{});
    TemperatureTracker& operator= (const TemperatureTracker& t);


    void setCurrentTemperature(double t);
    void printLast10Temperatures();

    ~TemperatureTracker();

};

