#include <iostream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <limits>
#include <utility>
#include <gtest/gtest.h>
#include <class.hpp>
#include "medical.hpp"
#include "wireless.hpp"

TEST(MedicalThermometerTest, ResolutionAndRange) {
    const double history[10] = {36.567, 36, 36, 36, 36, 36, 36, 36, 36, 36};
    TemperatureTracker ordinary("ORD-1", 1, 36.567, history);
    MedicalThermometer medical("MED-1", 2, 36.567, history);
    EXPECT_DOUBLE_EQ(ordinary.getCurrentTemperature(), 36.6);
    EXPECT_DOUBLE_EQ(medical.getCurrentTemperature(), 36.57);
    EXPECT_DOUBLE_EQ(medical.getLastTemperature(0), 36.57);

    TemperatureTracker& sensor = medical;
    const double invalidValues[] = {
        35.999, 42.001, std::numeric_limits<double>::quiet_NaN()
    };
    for (double value : invalidValues) {
        EXPECT_THROW(sensor.setCurrentTemperature(value), std::invalid_argument);
    }
    EXPECT_DOUBLE_EQ(medical.getCurrentTemperature(), 36.57);
    EXPECT_DOUBLE_EQ(medical.getLastTemperature(0), 36.57);
    sensor.setCurrentTemperature(42);
    EXPECT_DOUBLE_EQ(medical.getCurrentTemperature(), 42);
    EXPECT_DOUBLE_EQ(medical.getLastTemperature(9), 36.57);

    const double invalidHistory[10] = {36, 36, 36, 36, 36, 36, 36, 36, 36, 35};
    const int countBefore = TemperatureTracker::getObjectCount();
    EXPECT_THROW(MedicalThermometer("BAD", 3, 35, history), std::invalid_argument);
    EXPECT_THROW(MedicalThermometer("BAD", 3, 36, invalidHistory), std::invalid_argument);
    EXPECT_EQ(TemperatureTracker::getObjectCount(), countBefore);
}

TEST(WirelessThermometerTest, BeepsAndSendsCurrentTemperature) {
    const double history[10] = {36, 36, 36, 36, 36, 36, 36, 36, 36, 36};
    WirelessThermometer wireless("WIRELESS-1", 1, 36, history);
    wireless.setCurrentTemperature(36.567);
    EXPECT_THROW(wireless.setCurrentTemperature(35), std::invalid_argument);

    testing::internal::CaptureStdout();
    wireless.beep();
    wireless.send_T();
    EXPECT_EQ(testing::internal::GetCapturedStdout(),
              "Measurement completed: beep!\nTemperature sent: 36.57 C\n");
}


class TemperatureTrackerFixture : public ::testing::Test {
protected:
    double history[10] = {
        10, 11, 12, 13, 14, 15, 16, 17, 18, 19
    };

    TemperatureTracker source{
        "FACTORY1", 1, 25, history
    };
};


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

