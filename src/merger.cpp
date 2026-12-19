#include "merger.h"
#include <iostream>
#include <cmath>

const double RADIATED_MASS_FRACTION = 0.05;

bool simulateMerger(const BinarySystem* system,
                    MergerResult* result) {

    if (system == nullptr || result == nullptr) {
        return false;
    }

    if (!isValidBlackHole(&system->primary) ||
        !isValidBlackHole(&system->secondary)) {
        return false;
    }

    double initialMass = calculateTotalMass(system);
    double massRatio = calculateMassRatio(system);

    if (!std::isfinite(initialMass) ||
        !std::isfinite(massRatio) ||
        initialMass <= 0.0) {
        return false;
    }

    result->initialMassSolar = initialMass;
    result->massRatio = massRatio;

    result->radiatedMassSolar =
        initialMass * RADIATED_MASS_FRACTION;

    result->finalMassSolar =
        initialMass - result->radiatedMassSolar;

    // Illustrative phase durations, not physical predictions.
    result->inspiralDurationSeconds = 10.0;
    result->mergerDurationSeconds = 0.2;
    result->ringdownDurationSeconds = 0.5;

    result->totalDurationSeconds =
        result->inspiralDurationSeconds +
        result->mergerDurationSeconds +
        result->ringdownDurationSeconds;

    return std::isfinite(result->finalMassSolar) &&
           result->finalMassSolar > 0.0;
}

void displayMergerResult(const MergerResult* result) {

    if (result == nullptr) {
        std::cout << "Invalid merger result.\n";
        return;
    }

    std::cout << "\n=== Binary Black Hole Merger Simulation ===\n";

    std::cout << "Initial total mass: "
              << result->initialMassSolar
              << " solar masses\n";

    std::cout << "Mass ratio: "
              << result->massRatio << '\n';

    std::cout << "Radiated mass equivalent: "
              << result->radiatedMassSolar
              << " solar masses\n";

    std::cout << "Final black hole mass: "
              << result->finalMassSolar
              << " solar masses\n";

    std::cout << "\n--- Merger Phases ---\n";

    std::cout << "Inspiral: "
              << result->inspiralDurationSeconds
              << " seconds\n";

    std::cout << "Merger: "
              << result->mergerDurationSeconds
              << " seconds\n";

    std::cout << "Ringdown: "
              << result->ringdownDurationSeconds
              << " seconds\n";

    std::cout << "Total duration: "
              << result->totalDurationSeconds
              << " seconds\n";
}
