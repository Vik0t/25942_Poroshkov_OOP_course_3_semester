#include <algorithm>
#include <iostream>
#include <map>
#include <numeric>
#include "input.hpp"

long long bin_op(long long sum, int number) {
    return number % 2 == 0 ? sum + number : sum - number;
}

int main() {
    std::vector<int> first;
    std::vector<int> second;
    if (!readVectors(first, second)) {
        std::cerr << "Could not open the two input files\n";
        return 1;
    }

    std::cout << "First vector: "
              << std::accumulate(first.begin(), first.end(), 0LL, bin_op) << '\n';
    std::cout << "Second vector: "
              << std::accumulate(second.begin(), second.end(), 0LL, bin_op) << '\n';

    std::map<int, int> firstCounts;
    std::map<int, int> secondCounts;
    for (int number : first) {
        ++firstCounts[number];
    }
    for (int number : second) {
        ++secondCounts[number];
    }

    std::cout << "First vector (> 3):\n";
    for (const std::pair<const int, int>& entry : firstCounts) {
        if (entry.second > 3) {
            std::cout << entry.first << ": " << entry.second << '\n';
        }
    }

    std::cout << "Second vector (>= 2):\n";
    for (const std::pair<const int, int>& entry : secondCounts) {
        if (entry.second >= 2) {
            std::cout << entry.first << ": " << entry.second << '\n';
        }
    }

    std::cout << "Intersection (for):\n";
    for (const std::pair<const int, int>& entry : secondCounts) {
        const std::map<int, int>::const_iterator match = firstCounts.find(entry.first);
        if (entry.second >= 2 && match != firstCounts.end() && match->second > 3) {
            std::cout << entry.first << ": n1 = " << match->second
                      << ", n2 = " << entry.second << '\n';
        }
    }

    std::cout << "Intersection (for_each):\n";
    std::for_each(secondCounts.begin(), secondCounts.end(),
        [&firstCounts](const std::pair<const int, int>& entry) {
            const std::map<int, int>::const_iterator match = firstCounts.find(entry.first);
            if (entry.second >= 2 && match != firstCounts.end() && match->second > 3) {
                std::cout << entry.first << ": n1 = " << match->second
                          << ", n2 = " << entry.second << '\n';
            }
        });
}
