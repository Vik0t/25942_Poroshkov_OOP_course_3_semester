#pragma once

#include <algorithm>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

inline bool readNumbers(const std::string& fileName, std::vector<int>& numbers) {
    std::ifstream input(fileName);
    if (!input) {
        return false;
    }

    std::string line;
    while (std::getline(input, line)) {
        std::replace(line.begin(), line.end(), ',', ' ');
        std::stringstream values(line);
        int number;
        while (values >> number) {
            numbers.push_back(number);
        }
    }
    return true;
}

inline bool readVectors(std::vector<int>& first, std::vector<int>& second) {
    if (!readNumbers("s04_v1_42_1.txt", first) ||
        !readNumbers("s04_v1_42_2.txt", second)) {
        return false;
    }
    if (first.size() < second.size()) {
        first.swap(second);
    }
    return true;
}
