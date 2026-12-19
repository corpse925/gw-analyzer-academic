#include "fourier.h"
#include <iostream>
#include <cmath>

const double PI = 3.14159265358979323846;

bool computeDFT(
    const GravitationalWaveSignal* signal,
    FourierTransform* transform) {

    if (transform == nullptr) {
        return false;
    }

    *transform = {};

    if (signal == nullptr ||
        signal->sampleCount < 2 ||
        signal->sampleCount > MAX_SIGNAL_SAMPLES ||
        signal->sampleCount > MAX_FOURIER_SAMPLES ||
        !std::isfinite(signal->timeStep) ||
        signal->timeStep <= 0.0) {
        return false;
    }

    for (int n = 0; n < signal->sampleCount; n++) {
        if (!std::isfinite(signal->strain[n])) {
            return false;
        }
    }

    int N = signal->sampleCount;

    transform->sampleCount = (N / 2) + 1;
    transform->frequencyResolution =
        1.0 / (N * signal->timeStep);

    for (int k = 0; k < transform->sampleCount; k++) {

        double realSum = 0.0;
        double imaginarySum = 0.0;

        for (int n = 0; n < N; n++) {

            double angle =
                (2.0 * PI * k * n) / N;

            realSum +=
                signal->strain[n] * std::cos(angle);

            imaginarySum -=
                signal->strain[n] * std::sin(angle);
        }

        transform->real[k] = realSum;
        transform->imaginary[k] = imaginarySum;

        transform->magnitude[k] =
            std::sqrt(
                realSum * realSum +
                imaginarySum * imaginarySum
            ) / N;

        transform->frequency[k] =
            k * transform->frequencyResolution;
    }

    return true;
}

bool findDominantFrequency(
    const FourierTransform* transform,
    double* dominantFrequency) {

    if (dominantFrequency == nullptr) {
        return false;
    }

    *dominantFrequency = 0.0;

    if (transform == nullptr ||
        transform->sampleCount < 2 ||
        transform->sampleCount > MAX_FOURIER_SAMPLES) {
        return false;
    }

    int peakIndex = 1;

    for (int i = 1; i < transform->sampleCount; i++) {

        if (!std::isfinite(transform->magnitude[i]) ||
            !std::isfinite(transform->frequency[i])) {
            return false;
        }

        if (transform->magnitude[i] >
            transform->magnitude[peakIndex]) {
            peakIndex = i;
        }
    }

    *dominantFrequency =
        transform->frequency[peakIndex];

    return true;
}

void displayFourierSummary(
    const FourierTransform* transform) {

    if (transform == nullptr ||
        transform->sampleCount < 1) {
        std::cout << "Invalid Fourier transform.\n";
        return;
    }

    std::cout << "\n=== Fourier Transform Analysis ===\n";

    std::cout << "Frequency bins: "
              << transform->sampleCount << '\n';

    std::cout << "Frequency resolution: "
              << transform->frequencyResolution
              << " Hz\n";

    double dominantFrequency = 0.0;

    if (findDominantFrequency(
            transform, &dominantFrequency)) {

        std::cout << "Dominant frequency: "
                  << dominantFrequency << " Hz\n";
    }
}
