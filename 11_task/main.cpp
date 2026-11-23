#include "thermometer.hpp"

#include <iostream>

namespace {

void demonstrateDiamondProblem() {
    struct SignalBranch : public MedicalThermometer {
        using MedicalThermometer::MedicalThermometer;
    };

    struct DataTransferBranch : public MedicalThermometer {
        using MedicalThermometer::MedicalThermometer;
    };

    struct OrdinaryDiamond : public SignalBranch, public DataTransferBranch {
        OrdinaryDiamond() : SignalBranch(36.5), DataTransferBranch(38.0) {}
    };

    const OrdinaryDiamond thermometer;
    const MedicalThermometer& signalBase = static_cast<const SignalBranch&>(thermometer);
    const MedicalThermometer& dataBase = static_cast<const DataTransferBranch&>(thermometer);

    std::cout << "--- Without virtual inheritance ---\n";
    std::cout << "Temperature through signal branch: " << signalBase.getTemperature() << " C\n";
    std::cout << "Temperature through data branch: " << dataBase.getTemperature() << " C\n";
    std::cout << "Same base object: " << (&signalBase == &dataBase) << '\n';
}

}

int main() {
    std::cout << std::boolalpha;
    demonstrateDiamondProblem();

    const MedicalThermometerWithSignalAndDataTransfer thermometer(36.6, 880, "Bluetooth");
    const MedicalThermometerWithSignal& signalBranch = thermometer;
    const MedicalThermometerWithDataTransfer& dataBranch = thermometer;
    const MedicalThermometer& signalBase = signalBranch;
    const MedicalThermometer& dataBase = dataBranch;

    std::cout << "\n--- With virtual inheritance ---\n";
    std::cout << "Shared temperature: " << thermometer.getTemperature() << " C\n";
    std::cout << "Same base object: " << (&signalBase == &dataBase) << '\n';
    thermometer.beep();
    thermometer.showProtocol();
}
