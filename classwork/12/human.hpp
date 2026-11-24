#pragma once

#include <iostream>
#include <string>

namespace book {

class Human_basic {
protected:
    std::string name;

public:
    explicit Human_basic(const std::string& name) : name(name) {}
    virtual ~Human_basic() = default;

    virtual std::string get_info() const {
        return "Human: " + name;
    }
};

class Human_can_write : public Human_basic {
public:
    using Human_basic::Human_basic;
    virtual std::string write() const = 0;
};

class Student : public Human_can_write {
private:
    std::string uni;

public:
    Student(const std::string& name, const std::string& uni)
        : Human_can_write(name), uni(uni) {}

    std::string get_info() const override {
        return "Student: " + name + " from " + uni;
    }

    std::string write() const override {
        return name + " writes a term paper";
    }
};

}
