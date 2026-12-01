#include "car.hpp"
#include <iostream>

int main() {
    Car car(2400);
    WideWheels wheels(car);
    BodyKit tuned(wheels);

    std::cout << car.description() << '\n';
    std::cout << wheels.description() << '\n';
    std::cout << tuned.description() << '\n';

    for (int i = 1; i <= 5; ++i) {
        tuned.changeGear(i);
        std::cout << "Gear " << i << ": " << tuned.getSpeed() << " km/h\n";
    }

    car.setRpm(1200);
    std::cout << "Gear 5 at 1200 rpm: " << tuned.getSpeed() << " km/h\n";
    tuned.changeGear(-1);
    std::cout << "Reverse: " << tuned.getSpeed() << " km/h\n";
}
