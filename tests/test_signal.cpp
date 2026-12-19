#include "signal.h"
#include <iostream>
#include <cmath>

int main() {
    int passed = 0;

    BinarySystem system{};
    MergerResult merger{};
    GravitationalWaveSignal signal{};

    if (!createBinarySystem(&system, 30.0, 20.0) ||
        !simulateMerger(&system, &merger)) {
        std::cout << "FAIL: Initial merger setup\n";
        return 1;
    }
    passed++;

    if (!generateGravitationalWaveSignal(
            &merger, &signal, 2.0, 0.002)) {
        std::cout << "FAIL: Signal generation\n";
        return 1;
    }
    passed++;

    if (signal.sampleCount != 1001) {
        std::cout << "FAIL: Sample count\n";
        return 1;
    }
    passed++;

    if (std::fabs(signal.timeStep - 0.002) > 1e-12) {
        std::cout << "FAIL: Time step\n";
        return 1;
    }
    passed++;

    if (std::fabs(signal.samplingFrequency - 500.0) > 1e-10) {
        std::cout << "FAIL: Sampling frequency\n";
        return 1;
    }
    passed++;

    if (signal.time[0] != 0.0 ||
        std::fabs(signal.time[1000] - 2.0) > 1e-10) {
        std::cout << "FAIL: Time values\n";
        return 1;
    }
    passed++;

    bool allFinite = true;
    bool hasNonzeroStrain = false;

    for (int i = 0; i < signal.sampleCount; i++) {
        if (!std::isfinite(signal.time[i]) ||
            !std::isfinite(signal.strain[i])) {
            allFinite = false;
            break;
        }

        if (signal.strain[i] != 0.0) {
            hasNonzeroStrain = true;
        }
    }

    if (!allFinite || !hasNonzeroStrain) {
        std::cout << "FAIL: Signal numerical values\n";
        return 1;
    }
    passed++;

    if (generateGravitationalWaveSignal(
            nullptr, &signal, 2.0, 0.002)) {
        std::cout << "FAIL: Null merger accepted\n";
        return 1;
    }
    passed++;

    if (generateGravitationalWaveSignal(
            &merger, nullptr, 2.0, 0.002)) {
        std::cout << "FAIL: Null signal accepted\n";
        return 1;
    }
    passed++;

    if (generateGravitationalWaveSignal(
            &merger, &signal, 0.0, 0.002)) {
        std::cout << "FAIL: Invalid duration accepted\n";
        return 1;
    }
    passed++;

    if (generateGravitationalWaveSignal(
            &merger, &signal, 2.0, 0.0)) {
        std::cout << "FAIL: Invalid time step accepted\n";
        return 1;
    }
    passed++;

    if (generateGravitationalWaveSignal(
            &merger, &signal, 100.0, 0.001)) {
        std::cout << "FAIL: Excessive sample count accepted\n";
        return 1;
    }
    passed++;

    std::cout << "All " << passed
              << " Module 03 tests passed.\n";

    generateGravitationalWaveSignal(
        &merger, &signal, 2.0, 0.002);

    displaySignalSummary(&signal);

    return 0;
}
