#include <iostream>
#include <memory>

int main() {
    int* number = new int(17);
    int* observer = number;
    std::cout << "Single value: " << *number << '\n';
    delete number;
    // observer is dangling here. Dereferencing it would be undefined behavior.
    std::cout << "The old observer no longer points to a live object.\n";
    number = nullptr;
    observer = nullptr;

    const int size = 5;
    int* values = new int[size]{10, 20, 30, 40, 50};
    for (int i = 0; i < size; ++i) {
        std::cout << values[i] << ' ';
    }
    std::cout << '\n';

    const int position = 2;
    int* expanded = new int[size + 1];
    for (int i = 0; i < position; ++i) {
        expanded[i] = values[i];
    }
    expanded[position] = 25;
    for (int i = position; i < size; ++i) {
        expanded[i + 1] = values[i];
    }
    delete[] values;
    values = expanded;
    for (int i = 0; i < size + 1; ++i) {
        std::cout << values[i] << ' ';
    }
    std::cout << '\n';
    delete[] values;

    std::shared_ptr<int> owner = std::make_shared<int>(42);
    std::weak_ptr<int> smartObserver = owner;
    std::cout << "Live: " << *owner << '\n';
    owner.reset();
    if (smartObserver.expired()) {
        std::cout << "The smart observer detects that the object is gone.\n";
    }
}
