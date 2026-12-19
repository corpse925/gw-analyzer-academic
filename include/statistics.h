#ifndef STATISTICS_H
#define STATISTICS_H

#include "signal.h"

struct SignalStatistics {
    double mean;
    double minimum;
    double maximum;
    double rms;
    double variance;
    double standardDeviation;
    double peakAbsoluteStrain;
    int peakIndex;
};

bool computeSignalStatistics(
    const GravitationalWaveSignal* signal,
    SignalStatistics* statistics
);

void displaySignalStatistics(
    const SignalStatistics* statistics
);

#endif
