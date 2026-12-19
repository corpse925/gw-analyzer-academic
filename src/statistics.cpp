#include "statistics.h"
#include <iostream>
#include <cmath>

bool computeSignalStatistics(
    const GravitationalWaveSignal* signal,
    SignalStatistics* statistics) {

    if (statistics == nullptr) {
        return false;
    }

    *statistics = {};

    if (signal == nullptr ||
        signal->sampleCount < 2 ||
        signal->sampleCount > MAX_SIGNAL_SAMPLES ||
        !std::isfinite(signal->timeStep) ||
        signal->timeStep <= 0.0) {
        return false;
    }

    const double tolerance =
        std::fmax(1e-12, std::fabs(signal->timeStep) * 1e-9);

    for (int i = 0; i < signal->sampleCount; i++) {
        if (!std::isfinite(signal->time[i]) ||
            !std::isfinite(signal->strain[i])) {
            return false;
        }

        if (i > 0) {
            double expectedTime =
                signal->time[i - 1] + signal->timeStep;

            if (std::fabs(signal->time[i] - expectedTime) >
                tolerance) {
                return false;
            }
        }
    }

    double sum = 0.0;

    statistics->minimum = signal->strain[0];
    statistics->maximum = signal->strain[0];
    statistics->peakAbsoluteStrain =
        std::fabs(signal->strain[0]);

    statistics->peakIndex = 0;

    for (int i = 0; i < signal->sampleCount; i++) {
        double value = signal->strain[i];

        sum += value;

        if (value < statistics->minimum) {
            statistics->minimum = value;
        }

        if (value > statistics->maximum) {
            statistics->maximum = value;
        }

        if (std::fabs(value) >
            statistics->peakAbsoluteStrain) {
            statistics->peakAbsoluteStrain =
                std::fabs(value);
            statistics->peakIndex = i;
        }
    }

    double count = signal->sampleCount;

    statistics->mean = sum / count;

    double sumSquaredDeviations = 0.0;
    double sumSquares = 0.0;

    for (int i = 0; i < signal->sampleCount; i++) {
        double difference =
            signal->strain[i] - statistics->mean;

        sumSquaredDeviations += difference * difference;
        sumSquares += signal->strain[i] * signal->strain[i];
    }

    statistics->variance =
        sumSquaredDeviations / count;

    statistics->rms =
        std::sqrt(sumSquares / count);

    statistics->standardDeviation =
        std::sqrt(statistics->variance);

    if (!std::isfinite(statistics->mean) ||
        !std::isfinite(statistics->rms) ||
        !std::isfinite(statistics->variance) ||
        !std::isfinite(statistics->standardDeviation)) {
        *statistics = {};
        return false;
    }

    return true;
}

void displaySignalStatistics(
    const SignalStatistics* statistics) {

    if (statistics == nullptr) {
        std::cout << "Invalid statistics.\n";
        return;
    }

    std::cout << "\n=== Signal Statistical Analysis ===\n";

    std::cout << "Mean: "
              << statistics->mean << '\n';

    std::cout << "Minimum: "
              << statistics->minimum << '\n';

    std::cout << "Maximum: "
              << statistics->maximum << '\n';

    std::cout << "RMS: "
              << statistics->rms << '\n';

    std::cout << "Variance: "
              << statistics->variance << '\n';

    std::cout << "Standard deviation: "
              << statistics->standardDeviation << '\n';

    std::cout << "Peak absolute strain: "
              << statistics->peakAbsoluteStrain << '\n';

    std::cout << "Peak sample index: "
              << statistics->peakIndex << '\n';
}
