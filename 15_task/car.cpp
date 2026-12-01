#include "car.hpp"
#include <stdexcept>

namespace {
double calculateSpeed(int rpm, double ratio) {
    const double wheelLength = 2.0;
    const double finalDrive = 4.0;
    return rpm * wheelLength * 60 / (ratio * finalDrive * 1000);
}
}

ForwardGear::ForwardGear(int number) {
    const double ratios[] = {3.6, 2.1, 1.4, 1.0, 0.8};
    if (number < 1 || number > 5) {
        throw std::invalid_argument("Invalid gear");
    }
    ratio = ratios[number - 1];
}

double ForwardGear::speed(int rpm) const {
    return calculateSpeed(rpm, ratio);
}

double ReverseGear::speed(int rpm) const {
    return -calculateSpeed(rpm, 3.4);
}

Car::Car(int rpm) : gear(std::make_unique<ForwardGear>(1)) {
    setRpm(rpm);
}

void Car::setRpm(int value) {
    if (value < 0) {
        throw std::invalid_argument("Invalid rpm");
    }
    rpm = value;
}

void Car::changeGear(int number) {
    if (number == -1) {
        gear = std::make_unique<ReverseGear>();
    } else {
        gear = std::make_unique<ForwardGear>(number);
    }
}

double Car::getSpeed() const {
    return gear->speed(rpm);
}

std::string Car::description() const {
    return "Car";
}

CarDecorator::CarDecorator(Vehicle& car) : car(car) {}

void CarDecorator::changeGear(int number) {
    car.changeGear(number);
}

double CarDecorator::getSpeed() const {
    return car.getSpeed();
}

std::string CarDecorator::description() const {
    return car.description();
}

std::string WideWheels::description() const {
    return CarDecorator::description() + ", wide wheels";
}

std::string BodyKit::description() const {
    return CarDecorator::description() + ", body kit";
}
