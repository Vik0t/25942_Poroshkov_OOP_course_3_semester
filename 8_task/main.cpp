#include <iostream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <limits>
#include "class.hpp"
#include <utility>
int main() {
	const double history1[10] = { 20, 21, 22, 23, 24, 25, 26, 27, 28, 29 };
	TemperatureTracker t1("FACTORY1", 1, 25, history1);

	t1.printTemperature();
	t1.setCurrentTemperature(30);
	t1.printTemperature();
	t1.printLast10Temperatures();

	TemperatureTracker t2 = t1;
	t2.printTemperature();
	t2.setCurrentTemperature(35);
	t2.printTemperature();
	t2.printLast10Temperatures();

	const double history3[10] = { 10, 11, 12, 13, 14, 15, 16, 17, 18, 19 };
	TemperatureTracker t3("FACTORY3", 2, 15, history3);
	t3 = t1;
	t3.printTemperature();
	t3.setCurrentTemperature(40);
	t3.printTemperature();
	t3.printLast10Temperatures();


	const double history[10] = {
    10, 11, 12, 13, 14, 15, 16, 17, 18, 19
	};

	TemperatureTracker original("FACTORY1", 1, 25, history);

	std::cout << "\n--- COPY CONSTRUCTOR ---\n";

	TemperatureTracker copied(original);

	copied.setCurrentTemperature(30);
	original.printTemperature(); // 25
	copied.printTemperature();   // 30


	std::cout << "\n--- MOVE CONSTRUCTOR ---\n";

	TemperatureTracker moved(std::move(original));

	moved.printTemperature();          // 25
	moved.printLast10Temperatures();   // История источника.
	original.printLast10Temperatures(); // Сообщение о пустой истории.



	std::cout << "\n--- COPY ASSIGNMENT ---\n";

	TemperatureTracker copyTarget;
	copyTarget = copied;

	copyTarget.setCurrentTemperature(40);
	copied.printTemperature();     // 30
	copyTarget.printTemperature(); // 40



	std::cout << "\n--- MOVE ASSIGNMENT ---\n";

	TemperatureTracker moveTarget;
	moveTarget = std::move(moved);

	moveTarget.printTemperature();         // 25
	moveTarget.printLast10Temperatures();  // Переданная история.
	moved.printLast10Temperatures();       // Пустая история.
}
