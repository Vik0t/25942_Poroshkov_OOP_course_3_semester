#pragma once

#include <iostream>
#include <string>

namespace book {

class Human_basic {
protected:
    std::string name;
    std::string family_name;

public:
    Human_basic() : Human_basic("John", "Doe") {}

    Human_basic(const std::string& name, const std::string& family_name)
        : name(name), family_name(family_name) {
        std::cout << "Human_basic created\n";
    }

    ~Human_basic() {
        std::cout << "Human_basic destroyed\n";
    }

    const std::string& get_family_name() const {
        return family_name;
    }
};

class Human_alive : public Human_basic {
protected:
    unsigned birth_year;

public:
    Human_alive() : Human_alive("John", "Doe", 2000) {}

    Human_alive(const std::string& name, const std::string& family_name, unsigned birth_year)
        : Human_basic(name, family_name), birth_year(birth_year) {
        std::cout << "Human_alive created\n";
    }

    ~Human_alive() {
        std::cout << "Human_alive destroyed\n";
    }

    const std::string& get_name() const {
        return name;
    }

    unsigned get_birth_year() const {
        return birth_year;
    }
};

}
