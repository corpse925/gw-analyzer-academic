#include "blackhole.h"
#include <iostream>
#include <cmath>

const double SOLAR_MASS = 1.98847e30;
const double GRAVITATIONAL_CONSTANT = 6.67430e-11;
const double SPEED_OF_LIGHT = 299792458.0;

bool isValidBlackHole(const BlackHole* blackHole) {
    return blackHole != nullptr &&
           std::isfinite(blackHole->massSolar) &&
           blackHole->massSolar > 0.0;
}

bool createBinarySystem(BinarySystem* system,
                        double primaryMass,
                        double secondaryMass) {
    if (system == nullptr ||
        !std::isfinite(primaryMass) ||
        !std::isfinite(secondaryMass) ||
        primaryMass <= 0.0 ||
        secondaryMass <= 0.0) {
        return false;
    }

    system->primary.massSolar = primaryMass;
    system->secondary.massSolar = secondaryMass;

    return true;
}

double calculateTotalMass(const BinarySystem* system) {
    if (system == nullptr ||
        !isValidBlackHole(&system->primary) ||
        !isValidBlackHole(&system->secondary)) {
        return 0.0;
    }

    return system->primary.massSolar +
           system->secondary.massSolar;
}

double calculateMassRatio(const BinarySystem* system) {
    if (system == nullptr ||
        !isValidBlackHole(&system->primary) ||
        !isValidBlackHole(&system->secondary)) {
        return 0.0;
    }

    double larger = system->primary.massSolar;
    double smaller = system->secondary.massSolar;

    if (smaller > larger) {
        double temp = larger;
        larger = smaller;
        smaller = temp;
    }

    return smaller / larger;
}

double calculateSchwarzschildRadius(const BlackHole* blackHole) {
    if (!isValidBlackHole(blackHole)) {
        return 0.0;
    }

    double mass = blackHole->massSolar * SOLAR_MASS;

    return (2.0 * GRAVITATIONAL_CONSTANT * mass) /
           (SPEED_OF_LIGHT * SPEED_OF_LIGHT);
}

void displayBinarySystem(const BinarySystem* system) {
    if (system == nullptr ||
        !isValidBlackHole(&system->primary) ||
        !isValidBlackHole(&system->secondary)) {
        std::cout << "Invalid binary system.\n";
        return;
    }

    std::cout << "\n=== Binary Black Hole Configuration ===\n";
    std::cout << "Primary mass: "
              << system->primary.massSolar << " solar masses\n";

    std::cout << "Secondary mass: "
              << system->secondary.massSolar << " solar masses\n";

    std::cout << "Total mass: "
              << calculateTotalMass(system) << " solar masses\n";

    std::cout << "Mass ratio: "
              << calculateMassRatio(system) << '\n';

    std::cout << "Primary Schwarzschild radius: "
              << calculateSchwarzschildRadius(&system->primary)
              << " metres\n";

    std::cout << "Secondary Schwarzschild radius: "
              << calculateSchwarzschildRadius(&system->secondary)
              << " metres\n";
}
