#include "human.hpp"

int main() {
    book::Human_basic human("Alex");
    book::Student student("Ivan", "NSU");

    std::cout << "--- Pointers ---\n";
    const book::Human_basic* people[] = {&human, &student};
    for (const book::Human_basic* person : people) {
        std::cout << person->get_info() << '\n';
    }

    std::cout << "--- Copies ---\n";
    const book::Human_basic copies[] = {human, student};
    for (const book::Human_basic& person : copies) {
        std::cout << person.get_info() << '\n';
    }

    const book::Human_can_write& writer = student;
    std::cout << writer.write() << '\n';
}
