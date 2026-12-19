#include "fourier.h"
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

bool closeEnough(double a, double b,
                 double tolerance = 1e-9) {
    return std::fabs(a - b) <= tolerance;
}

void prepareSignal(GravitationalWaveSignal* signal) {
    const double PI = 3.14159265358979323846;

    signal->sampleCount = 100;
    signal->timeStep = 0.001;
    signal->samplingFrequency = 1000.0;

    for (int i = 0; i < signal->sampleCount; i++) {
        signal->time[i] = i * signal->timeStep;

        signal->strain[i] =
            std::sin(2.0 * PI * 10.0 * signal->time[i]);
    }
}

int main() {
    GravitationalWaveSignal signal{};
    FourierTransform transform{};

    prepareSignal(&signal);

    check(computeDFT(&signal, &transform),
          "Valid signal transformed successfully");

    check(transform.sampleCount == 51,
          "Correct number of non-negative frequency bins");

    check(closeEnough(transform.frequencyResolution, 10.0),
          "Frequency resolution calculated correctly");

    check(closeEnough(transform.frequency[1], 10.0),
          "Frequency bin calculated correctly");

    check(closeEnough(transform.magnitude[1], 0.5),
          "10 Hz sine wave magnitude calculated correctly");

    check(std::fabs(transform.real[1]) < 1e-9,
          "Real component calculated correctly");

    check(closeEnough(transform.imaginary[1], -50.0, 1e-9),
          "Imaginary component calculated correctly");

    double dominantFrequency = 0.0;

    check(findDominantFrequency(
              &transform, &dominantFrequency),
          "Dominant frequency detection successful");

    check(closeEnough(dominantFrequency, 10.0),
          "Dominant frequency detected as 10 Hz");

    check(!computeDFT(nullptr, &transform),
          "Null signal rejected");

    check(!computeDFT(&signal, nullptr),
          "Null transform rejected");

    signal.sampleCount = 1;

    check(!computeDFT(&signal, &transform),
          "Insufficient sample count rejected");

    prepareSignal(&signal);
    signal.sampleCount = MAX_SIGNAL_SAMPLES + 1;

    check(!computeDFT(&signal, &transform),
          "Excessive sample count rejected");

    prepareSignal(&signal);
    signal.timeStep = 0.0;

    check(!computeDFT(&signal, &transform),
          "Zero time step rejected");

    prepareSignal(&signal);
    signal.timeStep = -0.001;

    check(!computeDFT(&signal, &transform),
          "Negative time step rejected");

    prepareSignal(&signal);
    signal.timeStep =
        std::numeric_limits<double>::quiet_NaN();

    check(!computeDFT(&signal, &transform),
          "NaN time step rejected");

    prepareSignal(&signal);
    signal.strain[5] =
        std::numeric_limits<double>::quiet_NaN();

    check(!computeDFT(&signal, &transform),
          "NaN strain rejected");

    prepareSignal(&signal);
    signal.strain[5] =
        std::numeric_limits<double>::infinity();

    check(!computeDFT(&signal, &transform),
          "Infinite strain rejected");

    FourierTransform invalidTransform{};

    check(!findDominantFrequency(
              nullptr, &dominantFrequency),
          "Null Fourier transform rejected");

    check(!findDominantFrequency(
              &invalidTransform, &dominantFrequency),
          "Empty Fourier transform rejected");

    std::cout << "\nModule 05 Tests: "
              << passed << " passed, "
              << failed << " failed.\n";

    return failed == 0 ? 0 : 1;
}
