#include <iostream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <limits>
#include <gtest/gtest.h>
#include <class.hpp>

TEST(TemperatureTrackerTest, Constructors) {
    double history[10] = {10, 11, 12, 13, 14, 15, 16, 17, 18, 19};
    testing::internal::CaptureStdout();
    const TemperatureTracker<double> defaults;
    const TemperatureTracker<double> sensor("SN-123", 7, 25.5, history);

    EXPECT_EQ(testing::internal::GetCapturedStdout(),
              "TemperatureTracker default constructor | count =1\n"
              "TemperatureTracker initialization constructor | count =2\n");
    EXPECT_EQ(TemperatureTracker<double>::getObjectCount(), 2);
    EXPECT_EQ(defaults.getFactoryId(), "UNKNOWN");
    EXPECT_EQ(defaults.getId(), 0);
    EXPECT_DOUBLE_EQ(defaults.getCurrentTemperature(), 0.0);
    EXPECT_EQ(sensor.getFactoryId(), "SN-123");
    EXPECT_EQ(sensor.getId(), 7);
    EXPECT_DOUBLE_EQ(sensor.getCurrentTemperature(), 25.5);
    for (int i = 0; i < 10; ++i) {
        EXPECT_DOUBLE_EQ(defaults.getLastTemperature(i), 0.0);
        EXPECT_DOUBLE_EQ(sensor.getLastTemperature(i), history[i]);
    }
    history[0] = 777;
    EXPECT_DOUBLE_EQ(sensor.getLastTemperature(0), 10.0);

    testing::internal::CaptureStdout();
    {
        TemperatureTracker<double> temporary;
    }
    EXPECT_EQ(testing::internal::GetCapturedStdout(),
              "TemperatureTracker default constructor | count =3\n"
              "TemperatureTracker destructor | count =2\n");
    EXPECT_EQ(TemperatureTracker<double>::getObjectCount(), 2);
}

TEST(TemperatureTrackerTest, Normalization) {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double infinity = std::numeric_limits<double>::infinity();
    double history[10] = {10, 11, 12, 13, 14, 15, 16, 17, 18, 19};
    TemperatureTracker<double> sensor("", 1, 25.5, history);
    EXPECT_EQ(sensor.getFactoryId(), "UNKNOWN");
    const int count = TemperatureTracker<double>::getObjectCount();

    for (double invalid : {-500.0, 2000.0, nan, -infinity, infinity}) {
        EXPECT_THROW(sensor.setCurrentTemperature(invalid), std::invalid_argument);
        EXPECT_DOUBLE_EQ(sensor.getCurrentTemperature(), 25.5);
        for (int i = 0; i < 10; ++i) {
            EXPECT_DOUBLE_EQ(sensor.getLastTemperature(i), history[i]);
        }

        EXPECT_THROW((TemperatureTracker<double>("BAD", 2, invalid, history)),
                     std::invalid_argument);
        history[5] = invalid;
        EXPECT_THROW((TemperatureTracker<double>("BAD", 2, 25.5, history)),
                     std::invalid_argument);
        history[5] = 15;
        EXPECT_EQ(TemperatureTracker<double>::getObjectCount(), count);
    }

    sensor.setCurrentTemperature(-273);
    EXPECT_DOUBLE_EQ(sensor.getCurrentTemperature(), -273.0);
    sensor.setCurrentTemperature(1000);
    EXPECT_DOUBLE_EQ(sensor.getCurrentTemperature(), 1000.0);
    EXPECT_DOUBLE_EQ(sensor.getLastTemperature(9), -273.0);
}

TEST(TemperatureTrackerTest, CopyConstructor) {
    const double history[10] = {10, 11, 12, 13, 14, 15, 16, 17, 18, 19};
    TemperatureTracker<double>* copy = nullptr;
    {
        TemperatureTracker<double> original("SOURCE", 7, 25.5, history);
        testing::internal::CaptureStdout();
        copy = new TemperatureTracker<double>(original);

        EXPECT_EQ(testing::internal::GetCapturedStdout(), "TemperatureTracker copy constructor | count =2\n");
        EXPECT_EQ(copy->getFactoryId(), "SOURCE");
        EXPECT_EQ(copy->getId(), 7);
        EXPECT_DOUBLE_EQ(copy->getCurrentTemperature(), 25.5);
        for (int i = 0; i < 10; ++i) {
            EXPECT_DOUBLE_EQ(copy->getLastTemperature(i), history[i]);
        }
        copy->setId(8);
        copy->setCurrentTemperature(30.5);
        EXPECT_EQ(original.getId(), 7);
        EXPECT_DOUBLE_EQ(original.getCurrentTemperature(), 25.5);
        EXPECT_DOUBLE_EQ(original.getLastTemperature(0), 10.0);
        original.setCurrentTemperature(40.5);
    } // Проверяем копию после уничтожения оригинала.
    EXPECT_EQ(copy->getFactoryId(), "SOURCE");
    EXPECT_EQ(copy->getId(), 8);
    EXPECT_DOUBLE_EQ(copy->getCurrentTemperature(), 30.5);
    for (int i = 0; i < 9; ++i) {
        EXPECT_DOUBLE_EQ(copy->getLastTemperature(i), history[i + 1]);
    }
    EXPECT_DOUBLE_EQ(copy->getLastTemperature(9), 25.5);
    delete copy;
}

TEST(TemperatureTrackerTest, Assignment) {
    const double history[10] = {10, 11, 12, 13, 14, 15, 16, 17, 18, 19};
    const double emptyHistory[10]{};
    TemperatureTracker<double> target("TARGET", 2, 15, emptyHistory);
    {
        TemperatureTracker<double> source("SOURCE", 7, 25.5, history);
        testing::internal::CaptureStdout();
        TemperatureTracker<double>& result = (target = source);

        EXPECT_EQ(testing::internal::GetCapturedStdout(), "TemperatureTracker assignment operator | count =2\n");
        EXPECT_EQ(&result, &target);
        EXPECT_EQ(target.getFactoryId(), "TARGET");
        EXPECT_EQ(target.getId(), 7);
        EXPECT_DOUBLE_EQ(target.getCurrentTemperature(), 25.5);
        for (int i = 0; i < 10; ++i) {
            EXPECT_DOUBLE_EQ(target.getLastTemperature(i), history[i]);
        }
        target.setCurrentTemperature(30.5);
        EXPECT_DOUBLE_EQ(source.getCurrentTemperature(), 25.5);
        EXPECT_DOUBLE_EQ(source.getLastTemperature(0), 10.0);
        source.setCurrentTemperature(40.5);
        EXPECT_DOUBLE_EQ(target.getLastTemperature(9), 25.5);
    }
    target.setCurrentTemperature(35.5);
    const TemperatureTracker<double>& sameObject = target;
    EXPECT_EQ(&(target = sameObject), &target);
    EXPECT_EQ(target.getFactoryId(), "TARGET");
    EXPECT_EQ(target.getId(), 7);
    EXPECT_DOUBLE_EQ(target.getCurrentTemperature(), 35.5);
    for (int i = 0; i < 8; ++i) {
        EXPECT_DOUBLE_EQ(target.getLastTemperature(i), history[i + 2]);
    }
    EXPECT_DOUBLE_EQ(target.getLastTemperature(8), 25.5);
    EXPECT_DOUBLE_EQ(target.getLastTemperature(9), 30.5);
}

TEST(TemperatureTrackerTest, SettersAndHistory) {
    TemperatureTracker<double> sensor;
    sensor.setId(42);
    EXPECT_EQ(sensor.getId(), 42);
    EXPECT_EQ(sensor.getFactoryId(), "UNKNOWN");
    EXPECT_DOUBLE_EQ(sensor.getCurrentTemperature(), 0.0);

    sensor.setCurrentTemperature(25.5);
    EXPECT_DOUBLE_EQ(sensor.getCurrentTemperature(), 25.5);
    EXPECT_EQ(sensor.getId(), 42);
    for (int i = 0; i < 10; ++i) {
        EXPECT_DOUBLE_EQ(sensor.getLastTemperature(i), 0.0);
    }
    sensor.setCurrentTemperature(30.5);
    EXPECT_DOUBLE_EQ(sensor.getLastTemperature(9), 25.5);

    for (int temperature = 1; temperature <= 15; ++temperature) {
        sensor.setCurrentTemperature(temperature);
    }
    EXPECT_DOUBLE_EQ(sensor.getCurrentTemperature(), 15.0);
    for (int i = 0; i < 10; ++i) {
        EXPECT_DOUBLE_EQ(sensor.getLastTemperature(i), i + 5.0);
    }
}

TEST(TemperatureTrackerTest, InvalidHistoryIndex) {
    const TemperatureTracker<double> sensor;
    EXPECT_THROW(sensor.getLastTemperature(-1), std::out_of_range);
    EXPECT_THROW(sensor.getLastTemperature(10), std::out_of_range);
}

TEST(TemperatureTrackerTest, PrintFunctions) {
    const double history[10] = {10, 11, 12, 13, 14, 15, 16, 17, 18, 19};
    TemperatureTracker<double> sensor("SN-123", 1, 25.5, history);
    testing::internal::CaptureStdout();
    sensor.printTemperature();
    sensor.printLast10Temperatures();
   

    EXPECT_EQ(testing::internal::GetCapturedStdout(),
              "Current temperature: 25.5\n"
              "10\n11\n12\n13\n14\n15\n16\n17\n18\n19\n");
}

