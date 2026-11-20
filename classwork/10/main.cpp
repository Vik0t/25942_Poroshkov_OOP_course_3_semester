#include "human.hpp"

int main() {
    book::Human_basic first;
    book::Human_alive second("Alex", "Volk", 2000);

    std::cout << first.get_family_name() << '\n';
    std::cout << second.get_name() << " " << second.get_family_name()
              << " " << second.get_birth_year() << '\n';
}
