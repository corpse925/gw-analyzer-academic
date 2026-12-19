# System Architecture

## 1. Introduction

GW-Analyzer Academic Edition follows a modular procedural architecture implemented in C++17.

The application is divided into seven independent scientific-computing modules. Each module performs a specific operation and communicates with other modules through structures and functions.

The main application coordinates the execution of these modules.

## 2. Architectural Overview

The application follows this processing sequence:

1. Binary Black Hole Configuration
2. Binary Black Hole Merger Simulation
3. Gravitational Wave Signal Generation
4. Statistical Signal Analysis
5. Discrete Fourier Transform
6. Recursive Signal Analysis
7. Gravitational Wave Event Detection

The output of one module may serve as the input to another module.

## 3. Module Responsibilities

### Module 01: Binary Black Hole Configuration

Files:
- include/blackhole.h
- src/blackhole.cpp

Responsibilities:
- Validate black hole masses.
- Create a binary black hole system.
- Calculate total mass.
- Calculate mass ratio.
- Calculate Schwarzschild radius.

Output:
- BinarySystem structure.

### Module 02: Merger Simulation

Files:
- include/merger.h
- src/merger.cpp

Responsibilities:
- Simulate simplified merger phases.
- Estimate radiated mass.
- Calculate final black hole mass.
- Store phase durations.

Input:
- BinarySystem.

Output:
- MergerResult.

### Module 03: Signal Generation

Files:
- include/signal.h
- src/signal.cpp

Responsibilities:
- Generate synthetic gravitational-wave strain.
- Generate corresponding timestamps.
- Define sampling information.
- Model simplified waveform evolution.

Input:
- MergerResult.
- Signal duration.
- Time step.

Output:
- GravitationalWaveSignal.

### Module 04: Statistical Signal Analysis

Files:
- include/statistics.h
- src/statistics.cpp

Responsibilities:
- Calculate mean.
- Calculate minimum and maximum.
- Calculate RMS.
- Calculate variance and standard deviation.
- Identify peak absolute strain.

Input:
- GravitationalWaveSignal.

Output:
- SignalStatistics.

### Module 05: Fourier Analysis

Files:
- include/fourier.h
- src/fourier.cpp

Responsibilities:
- Compute the Discrete Fourier Transform.
- Calculate frequency bins.
- Calculate magnitude spectrum.
- Identify dominant frequency.

Input:
- GravitationalWaveSignal.

Output:
- FourierTransform.

### Module 06: Recursive Signal Analysis

Files:
- include/recursive_analysis.h
- src/recursive_analysis.cpp

Responsibilities:
- Find maximum signal amplitude recursively.
- Find minimum signal amplitude recursively.
- Calculate peak-to-peak amplitude.
- Identify maximum and minimum indices.

Input:
- GravitationalWaveSignal.

Output:
- RecursiveAnalysis.

### Module 07: Event Detection

Files:
- include/event_detection.h
- src/event_detection.cpp

Responsibilities:
- Apply an amplitude threshold.
- Identify consecutive above-threshold samples.
- Determine event boundaries.
- Calculate event duration.
- Identify peak amplitude.

Input:
- GravitationalWaveSignal.
- Detection threshold.

Output:
- EventDetectionResult.

## 4. Data Flow

The main application coordinates the modules.

```text
             USER INPUT
                  |
                  v
       BINARY BLACK HOLE SYSTEM
                  |
                  v
          MERGER SIMULATION
                  |
                  v
        GRAVITATIONAL WAVE SIGNAL
                  |
          +-------+-------+
          |       |       |
          v       v       v
      STATISTICS FOURIER RECURSIVE
          |       |       |
          v       v       v
       RESULTS RESULTS RESULTS
                  |
                  v
           EVENT DETECTION
                  |
                  v
             FINAL OUTPUT
