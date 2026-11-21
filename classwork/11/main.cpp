#include "../10/human.hpp"

namespace book {

class Human_weighted : public Human_alive {
protected:
    double weight = 0;

public:
    using Human_alive::Human_alive;

    Human_weighted(const std::string& name, const std::string& family_name,
                   unsigned year, double weight)
        : Human_alive(name, family_name, year), weight(weight) {}

    void set_weight(int value) {
        weight = value;
        std::cout << "Human (int): " << weight << '\n';
    }

    void set_weight(double value) {
        weight = value;
        std::cout << "Human (double): " << weight << '\n';
    }
};

class Student : public Human_weighted {
private:
    std::string uni;

public:
    Student(const std::string& name, const std::string& family_name,
            unsigned year, double weight, const std::string& uni)
        : Human_weighted(name, family_name, year, weight), uni(uni) {}

    using Human_weighted::set_weight;

    void set_weight(double value) {
        weight = value;
        std::cout << "Student from " << uni << " (double): " << weight << '\n';
    }
};

class StudentWithExactWeight : public Student {
public:
    using Student::Student;
    using Student::set_weight;
    void set_weight(int) = delete;
};

}

int main() {
    book::Human_weighted human("Alex", "Volk", 2000);
    human.set_weight(70);
    human.set_weight(70.5);

    book::Student student("Ivan", "Ivanov", 2007, 63, "NSU");
    student.set_weight(62);
    student.set_weight(62.2);
    student.Human_weighted::set_weight(62.2);

    book::StudentWithExactWeight second("Anna", "Petrova", 2006, 55, "NSU");
    second.set_weight(55.5);
}
