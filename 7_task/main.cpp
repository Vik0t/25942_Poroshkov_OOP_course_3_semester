#include <iostream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <limits>
#include "class.hpp"

int main() {
	const double history1[10] = { 20, 21, 22, 23, 24, 25, 26, 27, 28, 29 };
	TemperatureTracker<double> t1("FACTORY1", 1, 25, history1);

	t1.printTemperature();
	t1.setCurrentTemperature(30);
	t1.printTemperature();
	t1.printLast10Temperatures();

	TemperatureTracker<double> t2 = t1;
	t2.printTemperature();
	t2.setCurrentTemperature(35);
	t2.printTemperature();
	t2.printLast10Temperatures();

	const double history3[10] = { 10, 11, 12, 13, 14, 15, 16, 17, 18, 19 };
	TemperatureTracker<double> t3("FACTORY3", 2, 15, history3);
	t3 = t1;
	t3.printTemperature();
	t3.setCurrentTemperature(40);
	t3.printTemperature();
	t3.printLast10Temperatures();


	while (true) {
    std::cout << "Enter id and current temperature: ";

    try {
        if (!(std::cin >> t3)) {
            if (std::cin.eof()) {
                return 0;
            }

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "Enter two numbers\n";
            continue;
        }

        std::cout << t3 << '\n';
        break;
    }
    catch (const std::invalid_argument& error) {
        std::cout << "Error: " << error.what() << '\n';

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );
    }
}



}
