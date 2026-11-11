#include "class.hpp"

int TemperatureTracker::objectCount = 0;
unsigned long long TemperatureTracker::nextId = 0;
const std::string TemperatureTracker::className = "TemperatureTracker";

double TemperatureTracker::normalizeTemperature(double value) {
    if (!std::isfinite(value)) {
        throw std::invalid_argument("Temperature must be finite");
    }

    if (value < -273 || value > 1000) {
        throw std::invalid_argument(
            "Temperature must be between -273 and 1000"
        );
    }

    return value;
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
	objectCount++;
	std::cout << "TemperatureTracker copy constructor | count =" << objectCount<< std::endl;
}

TemperatureTracker::TemperatureTracker(const std::string& factoryId, int id, double current_temperature, const double (&history)[10]) :
		factoryId(factoryId.empty() ? "UNKNOWN" : factoryId), id(id), current_temperature(normalizeTemperature(current_temperature)), objectId(nextId++), last_10_temperatures(nullptr) {
		for (int i = 0; i < 10; ++i) {
			normalizeTemperature(history[i]);
		}
		last_10_temperatures = new double[10]{};
		for (int i = 0; i < 10; ++i) {
			last_10_temperatures[i] = history[i];
		}
		objectCount++;
		std::cout << "TemperatureTracker initialization constructor | count =" << objectCount<< std::endl;
	}

TemperatureTracker& TemperatureTracker::operator= (const TemperatureTracker& t){
    this->id = t.id;
    this->current_temperature = t.current_temperature;
    for (int i = 0; i < 10; ++i) {
        this->last_10_temperatures[i] = t.last_10_temperatures[i];
    }
	std::cout << "TemperatureTracker assignment operator | count =" << objectCount<< std::endl;
    return *this; // !!!
}


void TemperatureTracker::setCurrentTemperature(double t) {
    t = normalizeTemperature(t);

    for (int i = 0; i < 9; ++i) {
        last_10_temperatures[i] = last_10_temperatures[i + 1];
    }

    last_10_temperatures[9] = current_temperature;
    current_temperature = t;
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

std::string TemperatureTracker::getClassName() {
	return className;
}

std::ostream& operator<<(
    std::ostream& os, const TemperatureTracker& t) {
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


bool TemperatureTracker::operator<(
    const TemperatureTracker& other
) const {
    return id < other.id;
}
