#ifndef SIGNAL_H
#define SIGNAL_H

#include "merger.h"

const int MAX_SIGNAL_SAMPLES = 5000;

struct GravitationalWaveSignal {
    double time[MAX_SIGNAL_SAMPLES];
    double strain[MAX_SIGNAL_SAMPLES];
    int sampleCount;
    double timeStep;
    double samplingFrequency;
};

bool generateGravitationalWaveSignal(
    const MergerResult* merger,
    GravitationalWaveSignal* signal,
    double duration,
    double timeStep
);

void displaySignalSummary(
    const GravitationalWaveSignal* signal
);

#endif
