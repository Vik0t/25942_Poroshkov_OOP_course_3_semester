#include <iostream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <limits>
#include <utility>
#include <gtest/gtest.h>
#include <class.hpp>
#include "manufacturer.hpp"
#include "tuner.hpp"
#include "weatherStation.hpp"

class TemperatureTrackerFixture : public ::testing::Test {
protected:
    double history[10] = {
        10, 11, 12, 13, 14, 15, 16, 17, 18, 19
    };

    TemperatureTracker source{
        "FACTORY1", 1, 25, history
    };
};


TEST_F(TemperatureTrackerFixture, CalibrationAndManufacturer) {
    Manufacturer manufacturer;
    manufacturer.calibrateSensor(source, 0.5, 42);
    manufacturer.setMeasurements(source, 30, history);
    EXPECT_EQ(source.getFactoryId(), "FACTORY1");
    EXPECT_EQ(source.getId(), 42);
    EXPECT_DOUBLE_EQ(source.getCurrentTemperature(), 29.5);
    EXPECT_DOUBLE_EQ(source.getLastTemperature(9), 19);

    calibrateZero(source, 1.0);
    source.setCurrentTemperature(30);
    EXPECT_DOUBLE_EQ(source.getCurrentTemperature(), 29);
    EXPECT_DOUBLE_EQ(source.getLastTemperature(9), 29.5);

    Tuner tuner;
    tuner.calibrateZero(source, 2.0);
    source.setCurrentTemperature(30);
    EXPECT_DOUBLE_EQ(source.getCurrentTemperature(), 28);
    EXPECT_EQ(source.getId(), 42);
}

TEST_F(TemperatureTrackerFixture, WeatherStationOwnership) {
    TemperatureTracker second;
    second.setCurrentTemperature(17);
    const int countBefore = TemperatureTracker::getObjectCount();
    {
        WeatherStation station(source, second);
        EXPECT_EQ(TemperatureTracker::getObjectCount(), countBefore + 1);

        source.setCurrentTemperature(22);
        second.setCurrentTemperature(18);
        testing::internal::CaptureStdout();
        station.printTemperatures();
        EXPECT_EQ(testing::internal::GetCapturedStdout(),
                  "Built-in: 0\nExternal 1: 22\nExternal 2: 18\n");
    }
    EXPECT_EQ(TemperatureTracker::getObjectCount(), countBefore);
    EXPECT_DOUBLE_EQ(source.getCurrentTemperature(), 22);
    EXPECT_DOUBLE_EQ(second.getCurrentTemperature(), 18);
}

TEST_F(TemperatureTrackerFixture, MoveAssignment) {
    TemperatureTracker destination;

    const int countBefore = TemperatureTracker::getObjectCount();
    const int sourceId = source.getId();
    const double sourceTemperature = source.getCurrentTemperature();
    const std::string destinationFactoryId = destination.getFactoryId();

    TemperatureTracker& result = (destination = std::move(source));

    EXPECT_EQ(&result, &destination);
    EXPECT_EQ(TemperatureTracker::getObjectCount(), countBefore);

    EXPECT_EQ(destination.getId(), sourceId);
    EXPECT_DOUBLE_EQ(
        destination.getCurrentTemperature(),
        sourceTemperature
    );

    for (int i = 0; i < 10; ++i) {
        EXPECT_DOUBLE_EQ(
            destination.getLastTemperature(i),
            history[i]
        );
    }

    EXPECT_EQ(destination.getFactoryId(), destinationFactoryId);

    EXPECT_EQ(source.getId(), 0);
    EXPECT_DOUBLE_EQ(source.getCurrentTemperature(), 0);

    EXPECT_THROW(
        source.getLastTemperature(0),
        std::logic_error
    );
}

TEST_F(TemperatureTrackerFixture, MoveConstructor) {
    const int countBefore = TemperatureTracker::getObjectCount();
    TemperatureTracker destination(std::move(source));

    EXPECT_DOUBLE_EQ(destination.getCurrentTemperature(), 25);
    EXPECT_EQ(destination.getFactoryId(), "FACTORY1");
    EXPECT_EQ(destination.getId(), 1);
    for (int i = 0; i < 10; ++i) {
        EXPECT_DOUBLE_EQ(destination.getLastTemperature(i), history[i]);
    }
    EXPECT_EQ(TemperatureTracker::getObjectCount(), countBefore + 1);
    EXPECT_THROW(source.getLastTemperature(0), std::logic_error);
}
TEST(TemperatureTrackerTest, Constructors) {
    double history[10] = {10, 11, 12, 13, 14, 15, 16, 17, 18, 19};
    testing::internal::CaptureStdout();
    const TemperatureTracker defaults;
    const TemperatureTracker sensor("SN-123", 7, 25.5, history);

    EXPECT_EQ(testing::internal::GetCapturedStdout(),
              "TemperatureTracker default constructor | count =1\n"
              "TemperatureTracker initialization constructor | count =2\n");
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
}

TEST(TemperatureTrackerTest, Normalization) {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double infinity = std::numeric_limits<double>::infinity();
    const double history[10] = {-500, -273, 0, 25.5, 1000, 2000, nan, -infinity, infinity, 15};
    const double expected[10] = {-273, -273, 0, 25.5, 1000, 1000, 0, -273, 1000, 15};
    TemperatureTracker cold("", 1, -500, history);
    const TemperatureTracker hot("HOT", 2, 2000, history);

    EXPECT_EQ(cold.getFactoryId(), "UNKNOWN");
    EXPECT_DOUBLE_EQ(cold.getCurrentTemperature(), -273.0);
    EXPECT_DOUBLE_EQ(hot.getCurrentTemperature(), 1000.0);
    for (int i = 0; i < 10; ++i) {
        EXPECT_DOUBLE_EQ(cold.getLastTemperature(i), expected[i]);
        EXPECT_DOUBLE_EQ(hot.getLastTemperature(i), expected[i]);
    }
    cold.setCurrentTemperature(2000);
    EXPECT_DOUBLE_EQ(cold.getCurrentTemperature(), 1000.0);
    EXPECT_DOUBLE_EQ(cold.getLastTemperature(9), -273.0);
    cold.setCurrentTemperature(-500);
    EXPECT_DOUBLE_EQ(cold.getCurrentTemperature(), -273.0);
    EXPECT_DOUBLE_EQ(cold.getLastTemperature(9), 1000.0);
    cold.setCurrentTemperature(nan);
    EXPECT_DOUBLE_EQ(cold.getCurrentTemperature(), 0.0);
    EXPECT_DOUBLE_EQ(cold.getLastTemperature(9), -273.0);
    cold.setCurrentTemperature(infinity);
    EXPECT_DOUBLE_EQ(cold.getCurrentTemperature(), 1000.0);
    cold.setCurrentTemperature(-infinity);
    EXPECT_DOUBLE_EQ(cold.getCurrentTemperature(), -273.0);
    cold.setCurrentTemperature(-273);
    EXPECT_DOUBLE_EQ(cold.getCurrentTemperature(), -273.0);
    cold.setCurrentTemperature(1000);
    EXPECT_DOUBLE_EQ(cold.getCurrentTemperature(), 1000.0);
}

TEST(TemperatureTrackerTest, CopyConstructor) {
    const double history[10] = {10, 11, 12, 13, 14, 15, 16, 17, 18, 19};
    TemperatureTracker* copy = nullptr;
    {
        TemperatureTracker original("SOURCE", 7, 25.5, history);
        testing::internal::CaptureStdout();
        copy = new TemperatureTracker(original);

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
    TemperatureTracker target("TARGET", 2, 15, emptyHistory);
    {
        TemperatureTracker source("SOURCE", 7, 25.5, history);
        testing::internal::CaptureStdout();
        TemperatureTracker& result = (target = source);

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
    const TemperatureTracker& sameObject = target;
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
    TemperatureTracker sensor;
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
    const TemperatureTracker sensor;
    EXPECT_THROW(sensor.getLastTemperature(-1), std::out_of_range);
    EXPECT_THROW(sensor.getLastTemperature(10), std::out_of_range);
}

TEST(TemperatureTrackerTest, PrintFunctions) {
    const double history[10] = {10, 11, 12, 13, 14, 15, 16, 17, 18, 19};
    TemperatureTracker sensor("SN-123", 1, 25.5, history);
    testing::internal::CaptureStdout();
    sensor.printTemperature();
    sensor.printLast10Temperatures();
   

    EXPECT_EQ(testing::internal::GetCapturedStdout(),
              "Current temperature: 25.5\n"
              "10\n11\n12\n13\n14\n15\n16\n17\n18\n19\n");
}

