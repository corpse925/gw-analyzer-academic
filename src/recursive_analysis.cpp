#include "recursive_analysis.h"
#include <iostream>
#include <cmath>

double findMaximumRecursively(
    const double values[],
    int startIndex,
    int endIndex) {

    if (startIndex == endIndex) {
        return values[startIndex];
    }

    int middle = startIndex + (endIndex - startIndex) / 2;

    double leftMaximum =
        findMaximumRecursively(values, startIndex, middle);

    double rightMaximum =
        findMaximumRecursively(values, middle + 1, endIndex);

    return leftMaximum > rightMaximum
        ? leftMaximum
        : rightMaximum;
}

double findMinimumRecursively(
    const double values[],
    int startIndex,
    int endIndex) {

    if (startIndex == endIndex) {
        return values[startIndex];
    }

    int middle = startIndex + (endIndex - startIndex) / 2;

    double leftMinimum =
        findMinimumRecursively(values, startIndex, middle);

    double rightMinimum =
        findMinimumRecursively(values, middle + 1, endIndex);

    return leftMinimum < rightMinimum
        ? leftMinimum
        : rightMinimum;
}

bool analyzeSignalRecursively(
    const GravitationalWaveSignal* signal,
    RecursiveAnalysis* analysis,
    int startIndex,
    int endIndex) {

    if (analysis == nullptr) {
        return false;
    }

    *analysis = {};

    if (signal == nullptr ||
        signal->sampleCount < 1 ||
        signal->sampleCount > MAX_SIGNAL_SAMPLES ||
        startIndex < 0 ||
        endIndex >= signal->sampleCount ||
        startIndex > endIndex) {
        return false;
    }

    for (int i = startIndex; i <= endIndex; i++) {
        if (!std::isfinite(signal->strain[i])) {
            return false;
        }
    }

    analysis->maximumAmplitude =
        findMaximumRecursively(
            signal->strain, startIndex, endIndex);

    analysis->minimumAmplitude =
        findMinimumRecursively(
            signal->strain, startIndex, endIndex);

    analysis->maximumIndex = startIndex;
    analysis->minimumIndex = startIndex;

   for (int i = startIndex + 1; i <= endIndex; i++) {

    if (signal->strain[i] >
        signal->strain[analysis->maximumIndex]) {
        analysis->maximumIndex = i;
    }

    if (signal->strain[i] <
        signal->strain[analysis->minimumIndex]) {
        analysis->minimumIndex = i;
    }
}

    analysis->peakToPeakAmplitude =
        analysis->maximumAmplitude -
        analysis->minimumAmplitude;

    analysis->segmentsAnalyzed =
        endIndex - startIndex + 1;

    return true;
}

void displayRecursiveAnalysis(
    const RecursiveAnalysis* analysis) {

    if (analysis == nullptr) {
        std::cout << "Invalid recursive analysis.\n";
        return;
    }

    std::cout << "\n=== Recursive Signal Analysis ===\n";

    std::cout << "Maximum amplitude: "
              << analysis->maximumAmplitude << '\n';

    std::cout << "Minimum amplitude: "
              << analysis->minimumAmplitude << '\n';

    std::cout << "Peak-to-peak amplitude: "
              << analysis->peakToPeakAmplitude << '\n';

    std::cout << "Maximum index: "
              << analysis->maximumIndex << '\n';

    std::cout << "Minimum index: "
              << analysis->minimumIndex << '\n';

    std::cout << "Samples analyzed: "
              << analysis->segmentsAnalyzed << '\n';
}
