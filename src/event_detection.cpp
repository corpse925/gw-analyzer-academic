#include "event_detection.h"

#include <iostream>
#include <cmath>

bool detectGravitationalWaveEvents(
    const GravitationalWaveSignal* signal,
    EventDetectionResult* result,
    double threshold) {

    if (result == nullptr) {
        return false;
    }

    *result = {};

    if (signal == nullptr ||
        signal->sampleCount < 1 ||
        signal->sampleCount > MAX_SIGNAL_SAMPLES ||
        !std::isfinite(signal->timeStep) ||
        signal->timeStep <= 0.0 ||
        !std::isfinite(threshold) ||
        threshold <= 0.0) {
        return false;
    }

    for (int i = 0; i < signal->sampleCount; i++) {
        if (!std::isfinite(signal->time[i]) ||
            !std::isfinite(signal->strain[i])) {
            return false;
        }

        if (i > 0) {
            double expectedTime =
                signal->time[i - 1] + signal->timeStep;

            double tolerance =
                std::fmax(1e-12,
                         std::fabs(signal->timeStep) * 1e-9);

            if (std::fabs(signal->time[i] - expectedTime)
                > tolerance) {
                return false;
            }
        }
    }

    bool eventActive = false;

    for (int i = 0; i < signal->sampleCount; i++) {

        double amplitude = std::fabs(signal->strain[i]);

        if (amplitude >= threshold) {

            if (!eventActive) {

                if (result->eventCount >= MAX_DETECTED_EVENTS) {
                    *result = {};
                    return false;
                }

                GravitationalWaveEvent* event =
                    &result->events[result->eventCount];

                event->startIndex = i;
                event->endIndex = i;
                event->peakIndex = i;

                event->startTime = signal->time[i];
                event->endTime = signal->time[i];
                event->duration = 0.0;

                event->peakAmplitude = amplitude;

                eventActive = true;
            }
            else {

                GravitationalWaveEvent* event =
                    &result->events[result->eventCount];

                event->endIndex = i;
                event->endTime = signal->time[i];

                if (amplitude > event->peakAmplitude) {
                    event->peakAmplitude = amplitude;
                    event->peakIndex = i;
                }
            }
        }
        else if (eventActive) {

            GravitationalWaveEvent* event =
                &result->events[result->eventCount];

            event->duration =
                event->endTime - event->startTime;

            result->eventCount++;
            eventActive = false;
        }
    }

    if (eventActive) {

        GravitationalWaveEvent* event =
            &result->events[result->eventCount];

        event->duration =
            event->endTime - event->startTime;

        result->eventCount++;
    }

    return true;
}

void displayDetectedEvents(
    const EventDetectionResult* result) {

    if (result == nullptr) {
        std::cout << "Invalid event detection result.\n";
        return;
    }

    std::cout << "\n=== Gravitational Wave Event Detection ===\n";

    std::cout << "Events detected: "
              << result->eventCount << '\n';

    for (int i = 0; i < result->eventCount; i++) {

        const GravitationalWaveEvent* event =
            &result->events[i];

        std::cout << "\nEvent " << i + 1 << '\n';

        std::cout << "Start index: "
                  << event->startIndex << '\n';

        std::cout << "End index: "
                  << event->endIndex << '\n';

        std::cout << "Peak index: "
                  << event->peakIndex << '\n';

        std::cout << "Start time: "
                  << event->startTime << " seconds\n";

        std::cout << "End time: "
                  << event->endTime << " seconds\n";

        std::cout << "Duration: "
                  << event->duration << " seconds\n";

        std::cout << "Peak amplitude: "
                  << event->peakAmplitude << '\n';
    }
}
