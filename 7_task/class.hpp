#pragma once
#include <iostream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <limits>

#include "exceptions.hpp"

template<typename T>
class TemperatureTracker {
	const std::string factoryId;
	int id;
	T current_temperature;
    static int objectCount;
    static unsigned long long nextId;
    const unsigned long long objectId;
    static const std::string className;

    static T normalizeTemperature(T value);
	T* last_10_temperatures;

public:
    int getId() const;
    void setId(int newId);

    std::string getFactoryId() const;
    T getCurrentTemperature() const;
    T getLastTemperature(int index) const;
    unsigned long long getObjectId() const;

    TemperatureTracker();
    TemperatureTracker(const TemperatureTracker& t);
    TemperatureTracker(const std::string& factoryId, int id, T current_temperature, const T(&history)[10]);
    TemperatureTracker& operator= (const TemperatureTracker& t);


    template<typename U>
    friend std::ostream& operator<<(std::ostream& os, const TemperatureTracker<U>& t);

    template<typename U>
    friend std::istream& operator>>(std::istream& is, TemperatureTracker<U>& t);

	bool operator<(const TemperatureTracker& other) const;

    static std::string getClassName();
    void setCurrentTemperature(T t);
    void printLast10Temperatures() const;
    void printTemperature() const;
    static int getObjectCount();

    ~TemperatureTracker();
};


template<typename T>
int TemperatureTracker<T>::objectCount = 0;
template<typename T>
unsigned long long TemperatureTracker<T>::nextId = 0;
template<typename T>
const std::string TemperatureTracker<T>::className = "TemperatureTracker";

template<typename T>
T TemperatureTracker<T>::normalizeTemperature(T value) {
    if (!std::isfinite(value)) {
        throw InvalidTemperature("Temperature must be finite");
    }

    if (value < -273 || value > 1000) {
        throw InvalidTemperature(
            "Temperature must be between -273 and 1000"
        );
    }

    return value;
}

template<typename T>
int TemperatureTracker<T>::getId() const {
		return id;
}

template<typename T>
void TemperatureTracker<T>::setId(int newId) {
	id = newId;
}

template<typename T>
std::string TemperatureTracker<T>::getFactoryId() const {
	return factoryId;
}

template<typename T>
T TemperatureTracker<T>::getCurrentTemperature() const {
	return current_temperature;
}


template<typename T>
T TemperatureTracker<T>::getLastTemperature(int index) const {
	if (index < 0 || index >= 10) {
		throw InvalidHistoryIndex("Index must be between 0 and 9");
	}
	return last_10_temperatures[index];
}


template<typename T>
TemperatureTracker<T>::TemperatureTracker() : factoryId("UNKNOWN"),  current_temperature(0), objectId(nextId++), last_10_temperatures(new T[10]{}) {
	id = 0;
	objectCount++;
	std::cout << "TemperatureTracker default constructor | count =" << objectCount<< std::endl;
}

template<typename T>
TemperatureTracker<T>::TemperatureTracker(const TemperatureTracker& t) : factoryId(t.factoryId), objectId(nextId++), last_10_temperatures(new T[10]{}) {
	this->id = t.id;
	this->current_temperature = t.current_temperature;
	for (int i = 0; i < 10; ++i) {
		this->last_10_temperatures[i] = t.last_10_temperatures[i];
	}
	objectCount++;
	std::cout << "TemperatureTracker copy constructor | count =" << objectCount<< std::endl;
}

template<typename T>
TemperatureTracker<T>::TemperatureTracker(const std::string& factoryId, int id, T current_temperature, const T (&history)[10]) :
		factoryId(factoryId.empty() ? "UNKNOWN" : factoryId), id(id), current_temperature(normalizeTemperature(current_temperature)), objectId(nextId++), last_10_temperatures(nullptr) {
		for (int i = 0; i < 10; ++i) {
			normalizeTemperature(history[i]);
		}
		last_10_temperatures = new T[10]{};
		for (int i = 0; i < 10; ++i) {
			last_10_temperatures[i] = history[i];
		}
		objectCount++;
		std::cout << "TemperatureTracker initialization constructor | count =" << objectCount<< std::endl;
	}

template<typename T>
TemperatureTracker<T>& TemperatureTracker<T>::operator= (const TemperatureTracker& t){
    this->id = t.id;
    this->current_temperature = t.current_temperature;
    for (int i = 0; i < 10; ++i) {
        this->last_10_temperatures[i] = t.last_10_temperatures[i];
    }
	std::cout << "TemperatureTracker assignment operator | count =" << objectCount<< std::endl;
    return *this; // !!!
}


template<typename T>
void TemperatureTracker<T>::setCurrentTemperature(T t) {
    t = normalizeTemperature(t);

    for (int i = 0; i < 9; ++i) {
        last_10_temperatures[i] = last_10_temperatures[i + 1];
    }

    last_10_temperatures[9] = current_temperature;
    current_temperature = t;
}

template<typename T>
void TemperatureTracker<T>::printLast10Temperatures() const {
	for (int i = 0; i < 10; ++i) {
		std::cout << last_10_temperatures[i] << std::endl;
	}
}

template<typename T>
void TemperatureTracker<T>::printTemperature() const {
	std::cout << "Current temperature: " << current_temperature << std::endl;
}

template<typename T>
TemperatureTracker<T>::~TemperatureTracker() {
	delete[] last_10_temperatures;
	objectCount--;
	std::cout << "TemperatureTracker destructor | count =" << objectCount << std::endl;
}

template<typename T>
int TemperatureTracker<T>::getObjectCount() {
	return objectCount;
}

template<typename T>
unsigned long long TemperatureTracker<T>::getObjectId() const {
	return objectId;
}

template<typename T>
std::string TemperatureTracker<T>::getClassName() {
	return className;
}

template<typename U>
std::ostream& operator<<(
    std::ostream& os, const TemperatureTracker<U>& t) {
	os << t.className
   	   << " | objectId=" << t.objectId
	   << " | count=" << TemperatureTracker<U>::objectCount
	   << " | temperature=" << t.current_temperature;
	return os;
}

template<typename T>
std::istream& operator>>(std::istream& is, TemperatureTracker<T>& t) {
	int newId;
	T newTemperature;

	if (!(is >> newId >> newTemperature)) {
    	return is;
	}

	t.setCurrentTemperature(newTemperature);
	t.setId(newId);
	
	return is;
}


template<typename T>
bool TemperatureTracker<T>::operator<(
    const TemperatureTracker<T>& other
) const {
    return id < other.id;
}
