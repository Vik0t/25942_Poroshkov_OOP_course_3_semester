#include <iostream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <limits>
#include <gtest/gtest.h>
#include "class.hpp"

int main(int argc, char** argv) {
	::testing::InitGoogleTest(&argc, argv);
	const double history1[10] = { 20, 21, 22, 23, 24, 25, 26, 27, 28, 29 };
	TemperatureTracker t1("FACTORY1", 1, 25, history1);

	t1.printBook();
	t1.setCurrentTemperature(30);
	t1.printBook();
	t1.printLast10Temperatures();

	TemperatureTracker t2 = t1;
	t2.printBook();
	t2.setCurrentTemperature(35);
	t2.printBook();
	t2.printLast10Temperatures();

	const double history3[10] = { 10, 11, 12, 13, 14, 15, 16, 17, 18, 19 };
	TemperatureTracker t3("FACTORY3", 2, 15, history3);
	t3 = t1;
	t3.printBook();
	t3.setCurrentTemperature(40);
	t3.printBook();
	t3.printLast10Temperatures();

	return RUN_ALL_TESTS();
}
