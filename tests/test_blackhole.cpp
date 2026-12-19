#include "blackhole.h"
#include <iostream>
#include <cmath>

int main() {
    BinarySystem system{};

    if (!createBinarySystem(&system, 30.0, 20.0)) {
        std::cout << "FAIL: Binary configuration\n";
        return 1;
    }

    if (calculateTotalMass(&system) != 50.0) {
        std::cout << "FAIL: Total mass\n";
        return 1;
    }

    if (std::fabs(calculateMassRatio(&system) - 2.0 / 3.0) > 1e-10) {
        std::cout << "FAIL: Mass ratio\n";
        return 1;
    }

    if (calculateSchwarzschildRadius(&system.primary) <= 0.0) {
        std::cout << "FAIL: Schwarzschild radius\n";
        return 1;
    }

    if (createBinarySystem(&system, -10.0, 20.0)) {
        std::cout << "FAIL: Invalid mass accepted\n";
        return 1;
    }

    if (createBinarySystem(nullptr, 30.0, 20.0)) {
        std::cout << "FAIL: Null pointer accepted\n";
        return 1;
    }

    std::cout << "All 5 Module 01 tests passed.\n";
    displayBinarySystem(&system);

    return 0;
}
