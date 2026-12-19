#ifndef EVENT_DETECTION_H
#define EVENT_DETECTION_H

#include "signal.h"

const int MAX_DETECTED_EVENTS = 1000;

struct GravitationalWaveEvent {
    int startIndex;
    int endIndex;
    int peakIndex;

    double startTime;
    double endTime;
    double duration;

    double peakAmplitude;
};

struct EventDetectionResult {
    GravitationalWaveEvent events[MAX_DETECTED_EVENTS];
    int eventCount;
};

bool detectGravitationalWaveEvents(
    const GravitationalWaveSignal* signal,
    EventDetectionResult* result,
    double threshold
);

void displayDetectedEvents(
    const EventDetectionResult* result
);

#endif
