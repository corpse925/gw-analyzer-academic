#ifndef FOURIER_H
#define FOURIER_H

#include "signal.h"

const int MAX_FOURIER_SAMPLES = 5000;

struct FourierTransform {
    double real[MAX_FOURIER_SAMPLES];
    double imaginary[MAX_FOURIER_SAMPLES];
    double magnitude[MAX_FOURIER_SAMPLES];
    double frequency[MAX_FOURIER_SAMPLES];

    int sampleCount;
    double frequencyResolution;
};

bool computeDFT(
    const GravitationalWaveSignal* signal,
    FourierTransform* transform
);

bool findDominantFrequency(
    const FourierTransform* transform,
    double* dominantFrequency
);

void displayFourierSummary(
    const FourierTransform* transform
);

#endif
