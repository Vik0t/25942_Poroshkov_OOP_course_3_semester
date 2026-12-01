#pragma once

#include <memory>
#include <string>

class Gear {
public:
    virtual ~Gear() = default;
    virtual double speed(int rpm) const = 0;
};

class ForwardGear : public Gear {
    double ratio;

public:
    explicit ForwardGear(int number);
    double speed(int rpm) const override;
};

class ReverseGear : public Gear {
public:
    double speed(int rpm) const override;
};

class Vehicle {
public:
    virtual ~Vehicle() = default;
    virtual void changeGear(int number) = 0;
    virtual double getSpeed() const = 0;
    virtual std::string description() const = 0;
};

class Car : public Vehicle {
    int rpm;
    std::unique_ptr<Gear> gear;

public:
    explicit Car(int rpm);
    void setRpm(int value);
    void changeGear(int number) override;
    double getSpeed() const override;
    std::string description() const override;
};

class CarDecorator : public Vehicle {
    Vehicle& car;

public:
    explicit CarDecorator(Vehicle& car);
    void changeGear(int number) override;
    double getSpeed() const override;
    std::string description() const override;
};

class WideWheels : public CarDecorator {
public:
    using CarDecorator::CarDecorator;
    std::string description() const override;
};

class BodyKit : public CarDecorator {
public:
    using CarDecorator::CarDecorator;
    std::string description() const override;
};
