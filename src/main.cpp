#include "blackhole.h"
#include "merger.h"
#include "signal.h"
#include "statistics.h"
#include "fourier.h"
#include "recursive_analysis.h"
#include "event_detection.h"

#include <iostream>
#include <limits>

int main() {

    std::cout << "========================================\n";
    std::cout << "       GW-ANALYZER ACADEMIC EDITION\n";
    std::cout << " Gravitational Wave Simulation System\n";
    std::cout << "========================================\n";

    // STEP 1: Configure Binary Black Hole System

    double primaryMass;
    double secondaryMass;

    std::cout << "\nEnter primary black hole mass (solar masses): ";
    if (!(std::cin >> primaryMass)) {
        std::cout << "Invalid input.\n";
        return 1;
    }

    std::cout << "Enter secondary black hole mass (solar masses): ";
    if (!(std::cin >> secondaryMass)) {
        std::cout << "Invalid input.\n";
        return 1;
    }

    BinarySystem system = {};

    if (!createBinarySystem(
            &system, primaryMass, secondaryMass)) {
        std::cout << "Invalid black hole configuration.\n";
        return 1;
    }

    displayBinarySystem(&system);

    // STEP 2: Simulate Binary Black Hole Merger

    MergerResult merger = {};

    if (!simulateMerger(&system, &merger)) {
        std::cout << "Merger simulation failed.\n";
        return 1;
    }

    displayMergerResult(&merger);

    // STEP 3: Generate Gravitational Wave Signal

    GravitationalWaveSignal signal = {};

    const double duration = 2.0;
    const double timeStep = 0.002;

    if (!generateGravitationalWaveSignal(
            &merger, &signal, duration, timeStep)) {
        std::cout << "Signal generation failed.\n";
        return 1;
    }

    displaySignalSummary(&signal);

    // STEP 4: Statistical Signal Analysis

    SignalStatistics statistics = {};

    if (!computeSignalStatistics(
            &signal, &statistics)) {
        std::cout << "Statistical analysis failed.\n";
        return 1;
    }

    displaySignalStatistics(&statistics);

    // STEP 5: Discrete Fourier Transform

    FourierTransform transform = {};

    if (!computeDFT(&signal, &transform)) {
        std::cout << "Fourier transform failed.\n";
        return 1;
    }

    displayFourierSummary(&transform);

    double dominantFrequency = 0.0;

    if (findDominantFrequency(
            &transform, &dominantFrequency)) {

        std::cout << "\nDominant frequency: "
                  << dominantFrequency << " Hz\n";
    }
    else {
        std::cout << "\nDominant frequency could not be determined.\n";
    }

    // STEP 6: Recursive Signal Analysis

    RecursiveAnalysis recursiveAnalysis = {};

    if (!analyzeSignalRecursively(
            &signal,
            &recursiveAnalysis,
            0,
            signal.sampleCount - 1)) {

        std::cout << "Recursive analysis failed.\n";
        return 1;
    }

    displayRecursiveAnalysis(&recursiveAnalysis);

    // STEP 7: Gravitational Wave Event Detection

    EventDetectionResult eventResult = {};

    const double threshold = 5e-21;

    if (!detectGravitationalWaveEvents(
            &signal, &eventResult, threshold)) {

        std::cout << "Event detection failed.\n";
        return 1;
    }

    std::cout << "\nDetection threshold: "
              << threshold << '\n';

    displayDetectedEvents(&eventResult);

    // FINAL SUMMARY

    std::cout << "\n========================================\n";
    std::cout << "       ANALYSIS COMPLETED SUCCESSFULLY\n";
    std::cout << "========================================\n";

    std::cout << "Black hole system: Configured\n";
    std::cout << "Merger simulation: Completed\n";
    std::cout << "Signal generation: Completed\n";
    std::cout << "Statistical analysis: Completed\n";
    std::cout << "Fourier transform: Completed\n";
    std::cout << "Recursive analysis: Completed\n";
    std::cout << "Event detection: Completed\n";

    std::cout << "\nThank you for using GW-Analyzer.\n";

    return 0;
}
