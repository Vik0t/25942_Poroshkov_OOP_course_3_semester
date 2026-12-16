#include "csv.hpp"
#include <fstream>
#include <iostream>

int main(int argc, char** argv) {
    std::ifstream file(argc > 1 ? argv[1] : "test.csv");
    if (!file) {
        std::cerr << "Cannot open CSV\n";
        return 1;
    }
    try {
        CSVParser<int, std::string> parser(file, 0);
        for (const std::tuple<int, std::string>& row : parser) {
            std::cout << row << '\n';
        }
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
