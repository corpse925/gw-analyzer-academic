#include "merger.h"
#include <iostream>
#include <cmath>

bool approximatelyEqual(double a, double b) {
    return std::fabs(a - b) < 1e-10;
}

int main() {
    BinarySystem system{};
    MergerResult result{};

    int passed = 0;

    if (createBinarySystem(&system, 30.0, 20.0)) {
        passed++;
    } else {
        std::cout << "FAIL: Binary configuration\n";
        return 1;
    }

    if (simulateMerger(&system, &result) &&
        approximatelyEqual(result.initialMassSolar, 50.0)) {
        passed++;
    } else {
        std::cout << "FAIL: Initial mass\n";
        return 1;
    }

    if (approximatelyEqual(result.radiatedMassSolar, 2.5)) {
        passed++;
    } else {
        std::cout << "FAIL: Radiated mass\n";
        return 1;
    }

    if (approximatelyEqual(result.finalMassSolar, 47.5)) {
        passed++;
    } else {
        std::cout << "FAIL: Final mass\n";
        return 1;
    }

    if (approximatelyEqual(result.massRatio, 2.0 / 3.0)) {
        passed++;
    } else {
        std::cout << "FAIL: Mass ratio\n";
        return 1;
    }

    if (approximatelyEqual(result.totalDurationSeconds, 10.7)) {
        passed++;
    } else {
        std::cout << "FAIL: Total duration\n";
        return 1;
    }

    if (!simulateMerger(nullptr, &result)) {
        passed++;
    } else {
        std::cout << "FAIL: Null system accepted\n";
        return 1;
    }

    if (!simulateMerger(&system, nullptr)) {
        passed++;
    } else {
        std::cout << "FAIL: Null result accepted\n";
        return 1;
    }

    BinarySystem invalidSystem{};
    invalidSystem.primary.massSolar = -10.0;
    invalidSystem.secondary.massSolar = 20.0;

    if (!simulateMerger(&invalidSystem, &result)) {
        passed++;
    } else {
        std::cout << "FAIL: Invalid black hole accepted\n";
        return 1;
    }

    std::cout << "All " << passed
              << " Module 02 tests passed.\n";

    displayMergerResult(&result);

    return 0;
}
