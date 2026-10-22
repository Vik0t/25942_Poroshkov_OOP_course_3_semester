#include <iostream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <limits>
#include <gtest/gtest.h>

class TemperatureTracker {
	const std::string factoryId;
	int id;
	double current_temperature;


	void normalizeTemperature() {
		if (std::isnan(this->current_temperature)) {this->current_temperature=0;}
		if (this->current_temperature > 1000) {this->current_temperature=1000;}
		if (this->current_temperature < -273) {this->current_temperature=-273;}


		for(int i = 0; i < 10; ++i) {
			if (std::isnan(last_10_temperatures[i])) {last_10_temperatures[i]=0;}
			if (last_10_temperatures[i] > 1000) {last_10_temperatures[i]=1000;}
			if (last_10_temperatures[i] < -273) {last_10_temperatures[i]=-273;}
		}
	}
	double* last_10_temperatures;

public:

	int getId() const {
		return id;
	}

	void setId(int newId) {
		id = newId;
	}

	std::string getFactoryId() const {
		return factoryId;
	}

	double getCurrentTemperature() const {
		return current_temperature;
	}


	double getLastTemperature(int index) const {
		if (index < 0 || index >= 10) {
			throw std::out_of_range("Index must be between 0 and 9");
		}
		return last_10_temperatures[index];
	}



    TemperatureTracker::TemperatureTracker(TemperatureTracker&& t) {
        
        this->id = ++id;
        this->current_temperature = t.current_temperature;
        for (int i = 0; i < 10; ++i) {
            this->last_10_temperatures[i] = t.last_10_temperatures[i];
        }
        normalizeTemperature();
        std::cout << "move from id: " << a.personal_id << " to id: " << this->personal_id << std::endl;
    }




	TemperatureTracker() : factoryId("UNKNOWN"), id(0), current_temperature(0),  last_10_temperatures(new double[10]{}) {
		std::cout << "TemperatureTracker default constructor" << std::endl;
	}

	TemperatureTracker(const TemperatureTracker& t) : factoryId(t.factoryId),  last_10_temperatures(new double[10]{}) {

		this->id = t.id;
		this->current_temperature = t.current_temperature;
		for (int i = 0; i < 10; ++i) {
			this->last_10_temperatures[i] = t.last_10_temperatures[i];
		}
		normalizeTemperature();
		std::cout << "TemperatureTracker copy constructor" << std::endl;
	}

	TemperatureTracker(const std::string& factoryId, int id, double current_temperature, const double (&history)[10]) :
		factoryId(factoryId.empty() ? "UNKNOWN" : factoryId), id(id), current_temperature(current_temperature), last_10_temperatures(new double[10]{}) {
		for (int i = 0; i < 10; ++i) {
			last_10_temperatures[i] = history[i];
		}
		normalizeTemperature();
		std::cout << "TemperatureTracker initialization constructor" << std::endl;
	}

	TemperatureTracker& operator= (const TemperatureTracker& t){
        this->id = t.id;
        this->current_temperature = t.current_temperature;
        for (int i = 0; i < 10; ++i) {
            this->last_10_temperatures[i] = t.last_10_temperatures[i];
        }
        normalizeTemperature();
		std::cout << "TemperatureTracker assignment operator" << std::endl;
        return *this; // !!!

    }

	void printBook() {
		std::cout << "Current temperature: " << current_temperature << std::endl;
	}

	void setCurrentTemperature(double t) {
		for (int i = 0; i < 9; ++i) {
			last_10_temperatures[i] = last_10_temperatures[i + 1];
		}
		last_10_temperatures[9] = current_temperature;
		this->current_temperature = t;
		normalizeTemperature();
	}

	void printLast10Temperatures() {
		for (int i = 0; i < 10; ++i) {
			std::cout << last_10_temperatures[i] << std::endl;
		}
	}

	~TemperatureTracker() {
		delete[] last_10_temperatures;
	}

};


TEST(TemperatureTrackerTest, Constructors) {
    double history[10] = {10, 11, 12, 13, 14, 15, 16, 17, 18, 19};
    testing::internal::CaptureStdout();
    const TemperatureTracker defaults;
    const TemperatureTracker sensor("SN-123", 7, 25.5, history);

    EXPECT_EQ(testing::internal::GetCapturedStdout(),
              "TemperatureTracker default constructor\n"
              "TemperatureTracker initialization constructor\n");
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

        EXPECT_EQ(testing::internal::GetCapturedStdout(), "TemperatureTracker copy constructor\n");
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

        EXPECT_EQ(testing::internal::GetCapturedStdout(), "TemperatureTracker assignment operator\n");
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
    sensor.printBook();
    sensor.printLast10Temperatures();

    EXPECT_EQ(testing::internal::GetCapturedStdout(),
              "Current temperature: 25.5\n"
              "10\n11\n12\n13\n14\n15\n16\n17\n18\n19\n");
}




int main(int argc, char** argv) {
	::testing::InitGoogleTest(&argc, argv);
	const double history1[10] = {20, 21, 22, 23, 24, 25, 26, 27, 28, 29};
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

	const double history3[10] = {10, 11, 12, 13, 14, 15, 16, 17, 18, 19};
	TemperatureTracker t3("FACTORY3", 2, 15, history3);
	t3 = t1;
	t3.printBook();
	t3.setCurrentTemperature(40);
	t3.printBook();
	t3.printLast10Temperatures();

	return RUN_ALL_TESTS();
}
