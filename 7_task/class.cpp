#include <iostream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <limits>

#include "class.hpp"

int TemperatureTracker::objectCount = 0;
unsigned long long TemperatureTracker::nextId = 0;
const std::string TemperatureTracker::className = "TemperatureTracker";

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


TemperatureTracker::TemperatureTracker() : factoryId("UNKNOWN"),  current_temperature(0), objectId(nextId++), last_10_temperatures(new double[10]{}) {
	id = 0;
	objectCount++;
	
	std::cout << "TemperatureTracker default constructor | count =" << objectCount<< std::endl;
}

TemperatureTracker::TemperatureTracker(const TemperatureTracker& t) : factoryId(t.factoryId), objectId(nextId++), last_10_temperatures(new double[10]{}) {
	this->id = t.id;
	this->current_temperature = t.current_temperature;
	for (int i = 0; i < 10; ++i) {
		this->last_10_temperatures[i] = t.last_10_temperatures[i];
	}
	normalizeTemperature();
	objectCount++;
	std::cout << "TemperatureTracker copy constructor | count =" << objectCount<< std::endl;
}

TemperatureTracker::TemperatureTracker(const std::string& factoryId, int id, double current_temperature, const double (&history)[10]) :
		factoryId(factoryId.empty() ? "UNKNOWN" : factoryId), id(id), current_temperature(current_temperature), objectId(nextId++), last_10_temperatures(new double[10]{}) {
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
	std::cout << "TemperatureTracker destructor | count =" << objectCount << std::endl;
}

int TemperatureTracker::getObjectCount() {
	return objectCount;
}
	
unsigned long long TemperatureTracker::getObjectId() const {
	return objectId;
}

std::string TemperatureTracker::getClassName() const {
	return className;
}

std::ostream& operator<<(std::ostream& os, const TemperatureTracker& t) {
	os << t.className
   	   << " | objectId=" << t.objectId
	   << " | count=" << TemperatureTracker::objectCount
	   << " | temperature=" << t.current_temperature;
	return os;
}

std::istream& operator>>(std::istream& is, TemperatureTracker& t) {
	int newId;
	double newTemperature;

	if (!(is >> newId >> newTemperature)) {
    	return is;
	}

	t.setCurrentTemperature(newTemperature);
	t.setId(newId);
	
	return is;
}
