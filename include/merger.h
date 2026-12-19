#ifndef MERGER_H
#define MERGER_H

#include "blackhole.h"

struct MergerResult {
    double initialMassSolar;
    double radiatedMassSolar;
    double finalMassSolar;
    double massRatio;

    double inspiralDurationSeconds;
    double mergerDurationSeconds;
    double ringdownDurationSeconds;
    double totalDurationSeconds;
};

bool simulateMerger(const BinarySystem* system,
                    MergerResult* result);

void displayMergerResult(const MergerResult* result);

#endif
