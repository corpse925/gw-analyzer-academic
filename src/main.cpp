#include "blackhole.h"
#include "merger.h"
#include "signal.h"
#include "statistics.h"
#include "fourier.h"
#include "recursive_analysis.h"
#include "event_detection.h"

#include <iostream>
#include <iomanip>
#include <limits>
#include <cmath>

struct ApplicationState {
    BinarySystem system = {};
    MergerResult merger = {};
    GravitationalWaveSignal signal = {};
    SignalStatistics statistics = {};
    FourierTransform transform = {};
    RecursiveAnalysis recursive = {};
    EventDetectionResult events = {};

    bool systemReady = false;
    bool mergerReady = false;
    bool signalReady = false;
    bool statisticsReady = false;
    bool fourierReady = false;
    bool recursiveReady = false;
    bool eventsReady = false;

    double duration = 2.0;
    double timeStep = 0.002;
    double threshold = 5e-21;
};

bool readDouble(const char* prompt, double* value) {
    std::cout << prompt;

    if (!(std::cin >> *value)) {
        std::cout << "Invalid input. Please enter a number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return false;
    }

    if (!std::isfinite(*value)) {
        std::cout << "Value must be finite.\n";
        return false;
    }

    return true;
}

int readChoice() {
    int choice;

    std::cout << "\nSelect an option: ";

    if (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return -1;
    }

    return choice;
}

void printHeader() {
    std::cout << "\n============================================\n";
    std::cout << "       GW-ANALYZER ACADEMIC EDITION\n";
    std::cout << "   Gravitational Wave Analysis System\n";
    std::cout << "============================================\n";
}

void printMenu(const ApplicationState& state) {
    std::cout << "\n--------------- MAIN MENU ----------------\n";
    std::cout << "1. Configure Binary Black Hole System\n";
    std::cout << "2. Calculate Black Hole Properties\n";
    std::cout << "3. Run Merger Simulation\n";
    std::cout << "4. Generate Gravitational Wave Signal\n";
    std::cout << "5. Statistical Signal Analysis\n";
    std::cout << "6. Fourier Transform Analysis\n";
    std::cout << "7. Recursive Signal Analysis\n";
    std::cout << "8. Gravitational Wave Event Detection\n";
    std::cout << "9. Run Complete Analysis\n";
    std::cout << "0. Exit\n";
    std::cout << "------------------------------------------\n";

    std::cout << "System: " << (state.systemReady ? "Ready" : "Not configured")
              << " | Merger: " << (state.mergerReady ? "Ready" : "Pending")
              << " | Signal: " << (state.signalReady ? "Ready" : "Pending")
              << '\n';
}

bool configureSystem(ApplicationState* state) {
    double primaryMass, secondaryMass;

    std::cout << "\n=== MODULE 01: BLACK HOLE CONFIGURATION ===\n";

    if (!readDouble("Enter primary black hole mass (solar masses): ", &primaryMass))
        return false;

    if (!readDouble("Enter secondary black hole mass (solar masses): ", &secondaryMass))
        return false;

    BinarySystem system = {};

    if (!createBinarySystem(&system, primaryMass, secondaryMass)) {
        std::cout << "Invalid black hole configuration.\n";
        return false;
    }

    state->system = system;
    state->systemReady = true;

    state->mergerReady = false;
    state->signalReady = false;
    state->statisticsReady = false;
    state->fourierReady = false;
    state->recursiveReady = false;
    state->eventsReady = false;

    displayBinarySystem(&state->system);

    return true;
}

void calculateBlackHoleProperties(const ApplicationState& state) {
    if (!state.systemReady) {
        std::cout << "Please configure the binary system first.\n";
        return;
    }

    std::cout << "\n=== BLACK HOLE PROPERTIES ===\n";
    displayBinarySystem(&state.system);
}

bool runMerger(ApplicationState* state) {
    if (!state->systemReady) {
        std::cout << "Configure the binary system first.\n";
        return false;
    }

    std::cout << "\n=== MODULE 02: MERGER SIMULATION ===\n";

    MergerResult result = {};

    if (!simulateMerger(&state->system, &result)) {
        std::cout << "Merger simulation failed.\n";
        return false;
    }

    state->merger = result;
    state->mergerReady = true;

    state->signalReady = false;
    state->statisticsReady = false;
    state->fourierReady = false;
    state->recursiveReady = false;
    state->eventsReady = false;

    displayMergerResult(&state->merger);

    return true;
}

bool generateSignal(ApplicationState* state) {
    if (!state->mergerReady) {
        std::cout << "Run the merger simulation first.\n";
        return false;
    }

    std::cout << "\n=== MODULE 03: SIGNAL GENERATION ===\n";

    double duration, timeStep;

    if (!readDouble("Enter signal duration (seconds): ", &duration))
        return false;

    if (!readDouble("Enter time step (seconds): ", &timeStep))
        return false;

    if (duration <= 0.0 || timeStep <= 0.0) {
        std::cout << "Duration and time step must be positive.\n";
        return false;
    }

    GravitationalWaveSignal signal = {};

    if (!generateGravitationalWaveSignal(
            &state->merger, &signal, duration, timeStep)) {
        std::cout << "Signal generation failed.\n";
        return false;
    }

    state->signal = signal;
    state->duration = duration;
    state->timeStep = timeStep;
    state->signalReady = true;

    state->statisticsReady = false;
    state->fourierReady = false;
    state->recursiveReady = false;
    state->eventsReady = false;

    displaySignalSummary(&state->signal);

    return true;
}

bool runStatistics(ApplicationState* state) {
    if (!state->signalReady) {
        std::cout << "Generate a signal first.\n";
        return false;
    }

    std::cout << "\n=== MODULE 04: STATISTICAL ANALYSIS ===\n";

    SignalStatistics statistics = {};

    if (!computeSignalStatistics(&state->signal, &statistics)) {
        std::cout << "Statistical analysis failed.\n";
        return false;
    }

    state->statistics = statistics;
    state->statisticsReady = true;

    std::cout << "\n1. Display all statistics\n";
    std::cout << "2. Mean\n";
    std::cout << "3. RMS\n";
    std::cout << "4. Variance\n";
    std::cout << "5. Standard deviation\n";
    std::cout << "6. Minimum and maximum\n";
    std::cout << "7. Peak absolute strain\n";

    int choice = readChoice();

    switch (choice) {
        case 1:
            displaySignalStatistics(&state->statistics);
            break;
        case 2:
            std::cout << "Mean: " << statistics.mean << '\n';
            break;
        case 3:
            std::cout << "RMS: " << statistics.rms << '\n';
            break;
        case 4:
            std::cout << "Variance: " << statistics.variance << '\n';
            break;
        case 5:
            std::cout << "Standard deviation: "
                      << statistics.standardDeviation << '\n';
            break;
        case 6:
            std::cout << "Minimum: " << statistics.minimum
                      << "\nMaximum: " << statistics.maximum << '\n';
            break;
        case 7:
            std::cout << "Peak absolute strain: "
                      << statistics.peakAbsoluteStrain
                      << "\nPeak index: " << statistics.peakIndex << '\n';
            break;
        default:
            std::cout << "Invalid selection. All statistics are calculated and stored.\n";
            displaySignalStatistics(&state->statistics);
            break;
    }

    return true;
}

bool runFourier(ApplicationState* state) {
    if (!state->signalReady) {
        std::cout << "Generate a signal first.\n";
        return false;
    }

    std::cout << "\n=== MODULE 05: FOURIER TRANSFORM ===\n";

    FourierTransform transform = {};

    if (!computeDFT(&state->signal, &transform)) {
        std::cout << "Fourier transform failed.\n";
        return false;
    }

    state->transform = transform;
    state->fourierReady = true;

    displayFourierSummary(&state->transform);

    double dominantFrequency = 0.0;

    if (findDominantFrequency(&state->transform, &dominantFrequency)) {
        std::cout << "\nDominant frequency: "
                  << dominantFrequency << " Hz\n";
    } else {
        std::cout << "Dominant frequency could not be determined.\n";
    }

    return true;
}

bool runRecursiveAnalysis(ApplicationState* state) {
    if (!state->signalReady) {
        std::cout << "Generate a signal first.\n";
        return false;
    }

    std::cout << "\n=== MODULE 06: RECURSIVE ANALYSIS ===\n";

    RecursiveAnalysis result = {};

    if (!analyzeSignalRecursively(
            &state->signal, &result, 0,
            state->signal.sampleCount - 1)) {
        std::cout << "Recursive analysis failed.\n";
        return false;
    }

    state->recursive = result;
    state->recursiveReady = true;

    displayRecursiveAnalysis(&state->recursive);

    return true;
}

bool runEventDetection(ApplicationState* state) {
    if (!state->signalReady) {
        std::cout << "Generate a signal first.\n";
        return false;
    }

    std::cout << "\n=== MODULE 07: EVENT DETECTION ===\n";

    double threshold;

    if (!readDouble("Enter detection threshold: ", &threshold))
        return false;

    if (threshold <= 0.0) {
        std::cout << "Threshold must be positive.\n";
        return false;
    }

    EventDetectionResult result = {};

    if (!detectGravitationalWaveEvents(
            &state->signal, &result, threshold)) {
        std::cout << "Event detection failed.\n";
        return false;
    }

    state->threshold = threshold;
    state->events = result;
    state->eventsReady = true;

    std::cout << "Detection threshold: " << threshold << '\n';
    displayDetectedEvents(&state->events);

    return true;
}

void runCompleteAnalysis(ApplicationState* state) {
    std::cout << "\n========== COMPLETE ANALYSIS ==========\n";

    if (!state->systemReady && !configureSystem(state))
        return;

    if (!runMerger(state))
        return;

    if (!generateSignal(state))
        return;

    if (!runStatistics(state))
        return;

    if (!runFourier(state))
        return;

    if (!runRecursiveAnalysis(state))
        return;

    if (!runEventDetection(state))
        return;

    std::cout << "\n============================================\n";
    std::cout << "       ANALYSIS COMPLETED SUCCESSFULLY\n";
    std::cout << "============================================\n";
    std::cout << "All seven modules executed successfully.\n";
}

int main() {
    ApplicationState state;

    printHeader();

    while (true) {
        printMenu(state);

        int choice = readChoice();

        switch (choice) {
            case 1:
                configureSystem(&state);
                break;

            case 2:
                calculateBlackHoleProperties(state);
                break;

            case 3:
                runMerger(&state);
                break;

            case 4:
                generateSignal(&state);
                break;

            case 5:
                runStatistics(&state);
                break;

            case 6:
                runFourier(&state);
                break;

            case 7:
                runRecursiveAnalysis(&state);
                break;

            case 8:
                runEventDetection(&state);
                break;

            case 9:
                runCompleteAnalysis(&state);
                break;

            case 0:
                std::cout << "\nThank you for using GW-Analyzer.\n";
                return 0;

            default:
                std::cout << "\nInvalid option. Please try again.\n";
                break;
        }
    }
}
