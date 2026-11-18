#pragma once
#include <iostream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <limits>


class TemperatureTracker {
	const std::string factoryId;
	int id;
	double current_temperature;
    static int objectCount;
    const double temperatureScale = 10.0;

   


    void normalizeTemperature();
	double* last_10_temperatures;

protected:
    TemperatureTracker(const std::string& factoryId, int id, double temperature,
                       const double (&history)[10], double scale);

public:
    int getId() const;
    void setId(int newId);

    std::string getFactoryId() const;
    double getCurrentTemperature() const;
    double getLastTemperature(int index) const;


    TemperatureTracker();
    TemperatureTracker(const TemperatureTracker& t);
    TemperatureTracker(const std::string& factoryId, int id, double current_temperature, const double(&history)[10]);
    TemperatureTracker& operator= (const TemperatureTracker& t);
    TemperatureTracker& operator=(TemperatureTracker&& other);
    TemperatureTracker(TemperatureTracker&& t);



    virtual void setCurrentTemperature(double t);
    void printLast10Temperatures() const;
    void printTemperature() const;
    static int getObjectCount();

    virtual ~TemperatureTracker();
};
