#include <iostream>
#include <string>
#include <vector>

class TemperatureTracker {
	int factoryId;
	int id;
	int current_temperature;
	std::vector<int> last_10_temperatures(10);

	TemperatureTracker(const TemperatureTracker& t) {
		this->factoryId = t.factoryId;
		this->id = t.id;
		this->current_temperature = b.page_nums;
		this->l = b.publish_year;
	}

	TemperatureTracker(std::string author, std::string title, int page_nums, int publish_year) :
		author(author), title(title), page_nums(page_nums), publish_year(publish_year) {
		// дополнительная логика
	}


	public:
	void printBook() {
		std::cout << "Current temperature: " << current_temperature << std::endl;
	}

	int setCurrentTemperature(int t) {
		this->last_10_temperatures.push_back(current_temperature);
		this->current_temperature = t;
	}

	void printLast10Temperatures() {
		for (auto element : last) {

		}
	}
	


	~TemperatureTracker() {
	}






};