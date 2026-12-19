#include "statistics.h"
#include <iostream>
#include <cmath>
#include <limits>

int passed = 0;
int failed = 0;

void check(bool condition, const char* testName) {
    if (condition) {
        std::cout << "[PASS] " << testName << '\n';
        passed++;
    } else {
        std::cout << "[FAIL] " << testName << '\n';
        failed++;
    }
}

bool closeEnough(double a, double b, double tolerance = 1e-12) {
    return std::fabs(a - b) <= tolerance;
}

void prepareSignal(GravitationalWaveSignal* signal) {
    signal->sampleCount = 4;
    signal->timeStep = 0.5;
    signal->samplingFrequency = 2.0;

    for (int i = 0; i < 4; i++) {
        signal->time[i] = i * 0.5;
    }

    signal->strain[0] = -2.0;
    signal->strain[1] = 1.0;
    signal->strain[2] = 3.0;
    signal->strain[3] = 2.0;
}

int main() {
    GravitationalWaveSignal signal{};
    SignalStatistics statistics{};

    prepareSignal(&signal);

    check(computeSignalStatistics(&signal, &statistics),
          "Valid signal accepted");

    check(closeEnough(statistics.mean, 1.0),
          "Mean calculated correctly");

    check(closeEnough(statistics.minimum, -2.0),
          "Minimum calculated correctly");

    check(closeEnough(statistics.maximum, 3.0),
          "Maximum calculated correctly");

    check(closeEnough(statistics.rms, std::sqrt(4.5)),
          "RMS calculated correctly");

    check(closeEnough(statistics.variance, 3.5),
          "Population variance calculated correctly");

    check(closeEnough(statistics.standardDeviation,
                      std::sqrt(3.5)),
          "Standard deviation calculated correctly");

    check(closeEnough(statistics.peakAbsoluteStrain, 3.0),
          "Peak absolute strain calculated correctly");

    check(statistics.peakIndex == 2,
          "Peak sample index calculated correctly");

    check(!computeSignalStatistics(nullptr, &statistics),
          "Null signal rejected");

    check(statistics.mean == 0.0 &&
          statistics.variance == 0.0,
          "Statistics reset after invalid input");

    prepareSignal(&signal);
    signal.sampleCount = 1;

    check(!computeSignalStatistics(&signal, &statistics),
          "Insufficient sample count rejected");

    prepareSignal(&signal);
    signal.sampleCount = MAX_SIGNAL_SAMPLES + 1;

    check(!computeSignalStatistics(&signal, &statistics),
          "Excessive sample count rejected");

    prepareSignal(&signal);
    signal.timeStep = 0.0;

    check(!computeSignalStatistics(&signal, &statistics),
          "Zero time step rejected");

    prepareSignal(&signal);
    signal.timeStep = -0.5;

    check(!computeSignalStatistics(&signal, &statistics),
          "Negative time step rejected");

    prepareSignal(&signal);
    signal.timeStep = std::numeric_limits<double>::quiet_NaN();

    check(!computeSignalStatistics(&signal, &statistics),
          "NaN time step rejected");

    prepareSignal(&signal);
    signal.timeStep = std::numeric_limits<double>::infinity();

    check(!computeSignalStatistics(&signal, &statistics),
          "Infinite time step rejected");

    prepareSignal(&signal);
    signal.time[2] = std::numeric_limits<double>::quiet_NaN();

    check(!computeSignalStatistics(&signal, &statistics),
          "NaN timestamp rejected");

    prepareSignal(&signal);
    signal.time[2] = std::numeric_limits<double>::infinity();

    check(!computeSignalStatistics(&signal, &statistics),
          "Infinite timestamp rejected");

    prepareSignal(&signal);
    signal.time[2] = 1.25;

    check(!computeSignalStatistics(&signal, &statistics),
          "Inconsistent timestamp spacing rejected");

    std::cout << "\nModule 04 Tests: "
              << passed << " passed, "
              << failed << " failed.\n";

    return failed == 0 ? 0 : 1;
}
