#include "event_detection.h"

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

    signal.sampleCount = 10;
    signal.timeStep = 0.1;
    signal.samplingFrequency = 10.0;

    double values[] = {
        1.0, 2.0, 6.0, 8.0, 3.0,
        7.0, 9.0, 2.0, 1.0, 6.0
    };

    for (int i = 0; i < signal.sampleCount; i++) {
        signal.time[i] = i * signal.timeStep;
        signal.strain[i] = values[i];
    }

    EventDetectionResult result = {};

    // Test 1: Detection succeeds
    bool success = detectGravitationalWaveEvents(
        &signal, &result, 5.0);

    check(success, "Event detection succeeds");

    // Test 2: Correct number of events
    check(
        result.eventCount == 3,
        "Three separate events are detected"
    );

    // Test 3: First event boundaries
    check(
        result.events[0].startIndex == 2 &&
        result.events[0].endIndex == 3,
        "First event boundaries are correct"
    );

    // Test 4: First event peak
    check(
        result.events[0].peakAmplitude == 8.0 &&
        result.events[0].peakIndex == 3,
        "First event peak is correct"
    );

    // Test 5: First event duration
    check(
        std::fabs(result.events[0].duration - 0.1) < 1e-12,
        "First event duration is correct"
    );

    // Test 6: Second event boundaries
    check(
        result.events[1].startIndex == 5 &&
        result.events[1].endIndex == 6,
        "Second event boundaries are correct"
    );

    // Test 7: Second event peak
    check(
        result.events[1].peakAmplitude == 9.0 &&
        result.events[1].peakIndex == 6,
        "Second event peak is correct"
    );

    // Test 8: Third event at final sample
    check(
        result.events[2].startIndex == 9 &&
        result.events[2].endIndex == 9,
        "Event at final sample is detected"
    );

    // Test 9: Single-sample event duration
    check(
        result.events[2].duration == 0.0,
        "Single-sample event duration is zero"
    );

    // Test 10: No events below threshold
    success = detectGravitationalWaveEvents(
        &signal, &result, 20.0);

    check(
        success && result.eventCount == 0,
        "No events are reported below threshold"
    );

    // Test 11: Null signal
    check(
        !detectGravitationalWaveEvents(
            nullptr, &result, 5.0),
        "Null signal is rejected"
    );

    // Test 12: Null result
    check(
        !detectGravitationalWaveEvents(
            &signal, nullptr, 5.0),
        "Null result pointer is rejected"
    );

    // Test 13: Zero threshold
    check(
        !detectGravitationalWaveEvents(
            &signal, &result, 0.0),
        "Zero threshold is rejected"
    );

    // Test 14: Negative threshold
    check(
        !detectGravitationalWaveEvents(
            &signal, &result, -5.0),
        "Negative threshold is rejected"
    );

    // Test 15: NaN threshold
    check(
        !detectGravitationalWaveEvents(
            &signal, &result,
            std::numeric_limits<double>::quiet_NaN()),
        "NaN threshold is rejected"
    );

    // Test 16: Invalid time step
    signal.timeStep = 0.0;

    check(
        !detectGravitationalWaveEvents(
            &signal, &result, 5.0),
        "Zero time step is rejected"
    );

    signal.timeStep = 0.1;

    // Test 17: NaN timestamp
    signal.time[3] =
        std::numeric_limits<double>::quiet_NaN();

    check(
        !detectGravitationalWaveEvents(
            &signal, &result, 5.0),
        "NaN timestamp is rejected"
    );

    signal.time[3] = 0.3;

    // Test 18: Infinite strain
    signal.strain[3] =
        std::numeric_limits<double>::infinity();

    check(
        !detectGravitationalWaveEvents(
            &signal, &result, 5.0),
        "Infinite strain is rejected"
    );

    signal.strain[3] = 8.0;

    // Test 19: Inconsistent timestamps
    signal.time[4] = 0.45;

    check(
        !detectGravitationalWaveEvents(
            &signal, &result, 5.0),
        "Inconsistent timestamps are rejected"
    );

    // Restore timestamps
    for (int i = 0; i < signal.sampleCount; i++) {
        signal.time[i] = i * signal.timeStep;
    }

    // Test 20: Negative strain uses absolute amplitude
    signal.sampleCount = 4;

    signal.strain[0] = -1.0;
    signal.strain[1] = -7.0;
    signal.strain[2] = -8.0;
    signal.strain[3] = -2.0;

    success = detectGravitationalWaveEvents(
        &signal, &result, 5.0);

    check(
        success &&
        result.eventCount == 1 &&
        result.events[0].peakAmplitude == 8.0 &&
        result.events[0].peakIndex == 2,
        "Negative strain is detected using absolute amplitude"
    );

    std::cout << "\n================================\n";
    std::cout << "Module 07 Test Results\n";
    std::cout << "Passed: " << testsPassed << '\n';
    std::cout << "Failed: " << testsFailed << '\n';
    std::cout << "================================\n";

    return testsFailed == 0 ? 0 : 1;
}

