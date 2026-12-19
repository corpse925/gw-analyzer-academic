#include "signal.h"
#include <iostream>
#include <cmath>

const double PI = 3.14159265358979323846;
const double INITIAL_FREQUENCY = 20.0;
const double MERGER_FREQUENCY = 150.0;
const double INITIAL_STRAIN = 1.0e-21;
const double PEAK_STRAIN = 8.0e-21;
const double RINGDOWN_DECAY = 8.0;

bool generateGravitationalWaveSignal(
    const MergerResult* merger,
    GravitationalWaveSignal* signal,
    double duration,
    double timeStep) {

    if (signal == nullptr || merger == nullptr) {
        return false;
    }

    signal->sampleCount = 0;
    signal->timeStep = 0.0;
    signal->samplingFrequency = 0.0;

    if (!std::isfinite(duration) ||
        !std::isfinite(timeStep) ||
        duration <= 0.0 ||
        timeStep <= 0.0) {
        return false;
    }

    if (!std::isfinite(merger->inspiralDurationSeconds) ||
        !std::isfinite(merger->mergerDurationSeconds) ||
        !std::isfinite(merger->ringdownDurationSeconds) ||
        merger->inspiralDurationSeconds <= 0.0 ||
        merger->mergerDurationSeconds <= 0.0 ||
        merger->ringdownDurationSeconds <= 0.0) {
        return false;
    }

    double totalPhaseDuration =
        merger->inspiralDurationSeconds +
        merger->mergerDurationSeconds +
        merger->ringdownDurationSeconds;

    if (!std::isfinite(totalPhaseDuration) ||
        totalPhaseDuration <= 0.0) {
        return false;
    }

    double sampleEstimate = duration / timeStep;

    if (!std::isfinite(sampleEstimate) ||
        sampleEstimate >= MAX_SIGNAL_SAMPLES) {
        return false;
    }

    int sampleCount = static_cast<int>(sampleEstimate) + 1;

    if (sampleCount < 2 ||
        sampleCount > MAX_SIGNAL_SAMPLES) {
        return false;
    }

    double inspiralEnd =
        duration * merger->inspiralDurationSeconds /
        totalPhaseDuration;

    double mergerEnd =
        duration * (merger->inspiralDurationSeconds +
                    merger->mergerDurationSeconds) /
        totalPhaseDuration;

    double phase = 0.0;

    for (int i = 0; i < sampleCount; i++) {
        double t = i * timeStep;
        double strain = 0.0;
        double frequency = 0.0;
        double amplitude = 0.0;

        if (t < inspiralEnd) {
            double progress = t / inspiralEnd;

            frequency = INITIAL_FREQUENCY +
                (100.0 - INITIAL_FREQUENCY) * progress;

            amplitude = INITIAL_STRAIN +
                (PEAK_STRAIN * 0.65 - INITIAL_STRAIN) *
                progress;
        }
        else if (t < mergerEnd) {
            double progress =
                (t - inspiralEnd) / (mergerEnd - inspiralEnd);

            frequency = 100.0 +
                (MERGER_FREQUENCY - 100.0) * progress;

            amplitude = PEAK_STRAIN * 0.65 +
                (PEAK_STRAIN - PEAK_STRAIN * 0.65) *
                progress;
        }
        else {
            double ringdownTime = t - mergerEnd;

            frequency = MERGER_FREQUENCY;

            amplitude = PEAK_STRAIN *
                std::exp(-RINGDOWN_DECAY * ringdownTime);
        }

        if (i > 0) {
            phase += 2.0 * PI * frequency * timeStep;
        }

        strain = amplitude * std::sin(phase);

        signal->time[i] = t;
        signal->strain[i] = strain;
    }

    signal->sampleCount = sampleCount;
    signal->timeStep = timeStep;
    signal->samplingFrequency = 1.0 / timeStep;

    return true;
}

void displaySignalSummary(
    const GravitationalWaveSignal* signal) {

    if (signal == nullptr ||
        signal->sampleCount < 1 ||
        signal->sampleCount > MAX_SIGNAL_SAMPLES) {
        std::cout << "Invalid gravitational wave signal.\n";
        return;
    }

    double maximumStrain = signal->strain[0];
    double minimumStrain = signal->strain[0];
    double maximumAbsoluteStrain =
        std::fabs(signal->strain[0]);

    int peakIndex = 0;

    for (int i = 1; i < signal->sampleCount; i++) {
        if (signal->strain[i] > maximumStrain) {
            maximumStrain = signal->strain[i];
        }

        if (signal->strain[i] < minimumStrain) {
            minimumStrain = signal->strain[i];
        }

        if (std::fabs(signal->strain[i]) >
            maximumAbsoluteStrain) {
            maximumAbsoluteStrain =
                std::fabs(signal->strain[i]);
            peakIndex = i;
        }
    }

    std::cout << "\n=== Gravitational Wave Signal ===\n";

    std::cout << "Samples: "
              << signal->sampleCount << '\n';

    std::cout << "Time step: "
              << signal->timeStep << " seconds\n";

    std::cout << "Sampling frequency: "
              << signal->samplingFrequency << " Hz\n";

    std::cout << "Nyquist frequency: "
              << signal->samplingFrequency / 2.0
              << " Hz\n";

    std::cout << "Maximum strain: "
              << maximumStrain << '\n';

    std::cout << "Minimum strain: "
              << minimumStrain << '\n';

    std::cout << "Maximum absolute strain: "
              << maximumAbsoluteStrain
              << " at t = "
              << signal->time[peakIndex]
              << " seconds\n";
}
