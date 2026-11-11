#include <iostream>
#include <numeric>
#include <set>
#include "../../4_task/input.hpp"

void printStatistics(const std::vector<int>& numbers) {
    std::cout << "Size: " << numbers.size() << '\n';
    const std::set<int> uniqueNumbers(numbers.begin(), numbers.end());

    std::cout << "Occurrences (for):\n";
    for (int value : uniqueNumbers) {
        int count = 0;
        for (int number : numbers) {
            if (number == value) {
                ++count;
            }
        }
        std::cout << value << ": " << count << '\n';
    }

    std::cout << "Occurrences (std::count):\n";
    for (int value : uniqueNumbers) {
        std::cout << value << ": "
                  << std::count(numbers.begin(), numbers.end(), value) << '\n';
    }

    std::cout << "Sum (accumulate): "
              << std::accumulate(numbers.begin(), numbers.end(), 0LL) << '\n';
    std::cout << "Sum (reduce): "
              << std::reduce(numbers.begin(), numbers.end(), 0LL) << '\n';
    if (numbers.size() >= 10) {
        std::cout << "First 10: "
                  << std::accumulate(numbers.begin(), numbers.begin() + 10, 0LL) << '\n';
    }
}

int main() {
    std::vector<int> first;
    std::vector<int> second;
    if (!readVectors(first, second)) {
        std::cerr << "Could not open the two input files\n";
        return 1;
    }
    std::cout << "--- First vector ---\n";
    printStatistics(first);
    std::cout << "--- Second vector ---\n";
    printStatistics(second);
}
