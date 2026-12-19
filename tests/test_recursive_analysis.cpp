#include "recursive_analysis.h"

#include <iostream>
#include <cmath>
#include <limits>

int testsPassed = 0;
int testsFailed = 0;

void check(bool condition, const char* testName) {
    if (condition) {
        std::cout << "[PASS] " << testName << '\n';
        testsPassed++;
    } else {
        std::cout << "[FAIL] " << testName << '\n';
        testsFailed++;
    }
}

int main() {

    GravitationalWaveSignal signal = {};

    signal.sampleCount = 6;
    signal.timeStep = 0.01;
    signal.samplingFrequency = 100.0;

    double values[] = {
        2.0, -5.0, 8.0, 3.0, -9.0, 4.0
    };

    for (int i = 0; i < signal.sampleCount; i++) {
        signal.strain[i] = values[i];
        signal.time[i] = i * signal.timeStep;
    }

    RecursiveAnalysis analysis = {};

    // Test 1: Full signal analysis
    bool result = analyzeSignalRecursively(
        &signal, &analysis, 0, 5);

    check(result, "Full signal analysis succeeds");

    // Test 2: Maximum amplitude
    check(
        analysis.maximumAmplitude == 8.0,
        "Maximum amplitude is correct"
    );

    // Test 3: Minimum amplitude
    check(
        analysis.minimumAmplitude == -9.0,
        "Minimum amplitude is correct"
    );

    // Test 4: Maximum index
    check(
        analysis.maximumIndex == 2,
        "Maximum index is correct"
    );

    // Test 5: Minimum index
    check(
        analysis.minimumIndex == 4,
        "Minimum index is correct"
    );

    // Test 6: Peak-to-peak amplitude
    check(
        analysis.peakToPeakAmplitude == 17.0,
        "Peak-to-peak amplitude is correct"
    );

    // Test 7: Number of samples analyzed
    check(
        analysis.segmentsAnalyzed == 6,
        "Analyzed sample count is correct"
    );

    // Test 8: Partial range analysis
    result = analyzeSignalRecursively(
        &signal, &analysis, 1, 3);

    check(
        result &&
        analysis.maximumAmplitude == 8.0 &&
        analysis.minimumAmplitude == -5.0,
        "Partial range analysis succeeds"
    );

    // Test 9: Single sample analysis
    result = analyzeSignalRecursively(
        &signal, &analysis, 3, 3);

    check(
        result &&
        analysis.maximumAmplitude == 3.0 &&
        analysis.minimumAmplitude == 3.0 &&
        analysis.maximumIndex == 3 &&
        analysis.minimumIndex == 3,
        "Single sample analysis succeeds"
    );

    // Test 10: Null signal
    check(
        !analyzeSignalRecursively(
            nullptr, &analysis, 0, 5),
        "Null signal is rejected"
    );

    // Test 11: Null analysis pointer
    check(
        !analyzeSignalRecursively(
            &signal, nullptr, 0, 5),
        "Null analysis pointer is rejected"
    );

    // Test 12: Invalid starting index
    check(
        !analyzeSignalRecursively(
            &signal, &analysis, -1, 5),
        "Negative starting index is rejected"
    );

    // Test 13: Invalid ending index
    check(
        !analyzeSignalRecursively(
            &signal, &analysis, 0, 6),
        "Out-of-range ending index is rejected"
    );

    // Test 14: Reversed index range
    check(
        !analyzeSignalRecursively(
            &signal, &analysis, 4, 2),
        "Reversed index range is rejected"
    );

    // Test 15: NaN strain validation
    signal.strain[2] = std::numeric_limits<double>::quiet_NaN();

    result = analyzeSignalRecursively(
        &signal, &analysis, 0, 5);

    check(
        !result &&
        analysis.maximumAmplitude == 0.0 &&
        analysis.minimumAmplitude == 0.0,
        "NaN strain is rejected and results are reset"
    );

    // Test 16: Infinite strain validation
    signal.strain[2] = std::numeric_limits<double>::infinity();

    result = analyzeSignalRecursively(
        &signal, &analysis, 0, 5);

    check(
        !result &&
        analysis.maximumAmplitude == 0.0 &&
        analysis.minimumAmplitude == 0.0,
        "Infinite strain is rejected and results are reset"
    );

    // Restore valid signal
    signal.strain[2] = 8.0;

    // Test 17: Direct recursive maximum
    check(
        findMaximumRecursively(values, 0, 5) == 8.0,
        "Recursive maximum function works"
    );

    // Test 18: Direct recursive minimum
    check(
        findMinimumRecursively(values, 0, 5) == -9.0,
        "Recursive minimum function works"
    );

    // Test 19: Duplicate maximum — first occurrence
    double duplicateValues[] = {4.0, 9.0, 2.0, 9.0};

    signal.sampleCount = 4;

    for (int i = 0; i < 4; i++) {
        signal.strain[i] = duplicateValues[i];
    }

    result = analyzeSignalRecursively(
        &signal, &analysis, 0, 3);

    check(
        result && analysis.maximumIndex == 1,
        "First occurrence of duplicate maximum is selected"
    );

    // Test 20: Duplicate minimum — first occurrence
    double duplicateMinimum[] = {-4.0, 3.0, -4.0, 1.0};

    for (int i = 0; i < 4; i++) {
        signal.strain[i] = duplicateMinimum[i];
    }

    result = analyzeSignalRecursively(
        &signal, &analysis, 0, 3);

    check(
        result && analysis.minimumIndex == 0,
        "First occurrence of duplicate minimum is selected"
    );

    std::cout << "\n================================\n";
    std::cout << "Module 06 Test Results\n";
    std::cout << "Passed: " << testsPassed << '\n';
    std::cout << "Failed: " << testsFailed << '\n';
    std::cout << "================================\n";

    return testsFailed == 0 ? 0 : 1;
}
