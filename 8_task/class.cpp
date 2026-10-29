#include <iostream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <limits>

#include "class.hpp"

int TemperatureTracker::objectCount = 0;

void TemperatureTracker::normalizeTemperature() {
	if (std::isnan(this->current_temperature)) {this->current_temperature=0;}
	if (this->current_temperature > 1000) {this->current_temperature=1000;}
	if (this->current_temperature < -273) {this->current_temperature=-273;}
	for(int i = 0; i < 10; ++i) {
		if (std::isnan(last_10_temperatures[i])) {last_10_temperatures[i]=0;}
		if (last_10_temperatures[i] > 1000) {last_10_temperatures[i]=1000;}
		if (last_10_temperatures[i] < -273) {last_10_temperatures[i]=-273;}
	}
}

int TemperatureTracker::getId() const {
		return id;
}

void TemperatureTracker::setId(int newId) {
	id = newId;
}

std::string TemperatureTracker::getFactoryId() const {
	return factoryId;
}

double TemperatureTracker::getCurrentTemperature() const {
	return current_temperature;
}


double TemperatureTracker::getLastTemperature(int index) const {
	if (index < 0 || index >= 10) {
		throw std::out_of_range("Index must be between 0 and 9");
	}
	return last_10_temperatures[index];
}


TemperatureTracker::TemperatureTracker() : factoryId("UNKNOWN"),  current_temperature(0),  last_10_temperatures(new double[10]{}) {
	id = 0;
	objectCount++;
	std::cout << "TemperatureTracker default constructor | count =" << objectCount<< std::endl;
}

TemperatureTracker::TemperatureTracker(const TemperatureTracker& t) : factoryId(t.factoryId),  last_10_temperatures(new double[10]{}) {
	this->id = t.id;
	this->current_temperature = t.current_temperature;
	for (int i = 0; i < 10; ++i) {
		this->last_10_temperatures[i] = t.last_10_temperatures[i];
	}
	normalizeTemperature();
	objectCount++;
	std::cout << "TemperatureTracker copy constructor | count =" << objectCount<< std::endl;
}

TemperatureTracker::TemperatureTracker(TemperatureTracker&& t) {
	this->id = ++id;
	this->current_temperature = t.current_temperature;
	for (int i = 0; i < 10; ++i) {
		this->last_10_temperatures[i] = t.last_10_temperatures[i];
	}
	normalizeTemperature();
	objectCount++;
	std::cout << "move from id: " << t.id << " to id: " << this->id << std::endl;

}

TemperatureTracker::TemperatureTracker(const std::string& factoryId, int id, double current_temperature, const double (&history)[10]) :
		factoryId(factoryId.empty() ? "UNKNOWN" : factoryId), id(id), current_temperature(current_temperature), last_10_temperatures(new double[10]{}) {
		for (int i = 0; i < 10; ++i) {
			last_10_temperatures[i] = history[i];
		}
		normalizeTemperature();
		objectCount++;
		std::cout << "TemperatureTracker initialization constructor | count =" << objectCount<< std::endl;
	}

TemperatureTracker& TemperatureTracker::operator= (const TemperatureTracker& t){
    this->id = t.id;
    this->current_temperature = t.current_temperature;
    for (int i = 0; i < 10; ++i) {
        this->last_10_temperatures[i] = t.last_10_temperatures[i];
    }
    normalizeTemperature();
	std::cout << "TemperatureTracker assignment operator | count =" << objectCount<< std::endl;
    return *this; // !!!
}

TemperatureTracker& TemperatureTracker::operator= (const TemperatureTracker&& t) {
	this->id = t.id;
	this->current_temperature = t.current_temperature;
	for (int i = 0; i < 10; ++i) {
		this->last_10_temperatures[i] = t.last_10_temperatures[i];
	}
	normalizeTemperature();
	std::cout << "TemperatureTracker assignment operator | count =" << objectCount << std::endl;

	t.current_temperature = 0;
	t.factoryId = "";
	delete[] t.last_10_temperatures;

	return *this; // !!!
}


void TemperatureTracker::setCurrentTemperature(double t) {
	for (int i = 0; i < 9; ++i) {
		last_10_temperatures[i] = last_10_temperatures[i + 1];
	}
	last_10_temperatures[9] = current_temperature;
	this->current_temperature = t;
	normalizeTemperature();
}

void TemperatureTracker::printLast10Temperatures() const {
	for (int i = 0; i < 10; ++i) {
		std::cout << last_10_temperatures[i] << std::endl;
	}
}

void TemperatureTracker::printTemperature() const {
	std::cout << "Current temperature: " << current_temperature << std::endl;
}

TemperatureTracker::~TemperatureTracker() {
	delete[] last_10_temperatures;
	objectCount--;
}

int TemperatureTracker::getObjectCount() {
	return objectCount;
}
	