#ifndef RECURSIVE_ANALYSIS_H
#define RECURSIVE_ANALYSIS_H

#include "signal.h"

struct RecursiveAnalysis {
    double maximumAmplitude;
    double minimumAmplitude;
    double peakToPeakAmplitude;

    int maximumIndex;
    int minimumIndex;

    int segmentsAnalyzed;
};

bool analyzeSignalRecursively(
    const GravitationalWaveSignal* signal,
    RecursiveAnalysis* analysis,
    int startIndex,
    int endIndex
);

double findMaximumRecursively(
    const double values[],
    int startIndex,
    int endIndex
);

double findMinimumRecursively(
    const double values[],
    int startIndex,
    int endIndex
);

void displayRecursiveAnalysis(
    const RecursiveAnalysis* analysis
);

#endif
