#include "supplier.hpp"
#include <iostream>

int main() {
    MedicalSupplier medical;
    SignalSupplier signal;
    DataTransferSupplier wireless;

    const ThermometerSupplier* suppliers[] = {&medical, &signal, &wireless};
    for (const ThermometerSupplier* supplier : suppliers) {
        supplier->printOffer(5);
        std::cout << '\n';
    }
}
