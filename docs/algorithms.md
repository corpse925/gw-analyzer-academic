# Algorithm Design and Mathematical Foundations

## 1. Introduction

GW-Analyzer implements seven computational modules using procedural programming and numerical methods.

This document describes the algorithms, mathematical equations and computational approaches used in each module.

---

## 2. Module 01: Binary Black Hole Configuration

### 2.1 Mass Validation

The program checks whether both black hole masses are finite and greater than zero.

### 2.2 Total Mass

The total mass of the binary system is:

M_total = M1 + M2

Where:
- M1 = Primary black hole mass.
- M2 = Secondary black hole mass.

### 2.3 Mass Ratio

The mass ratio is calculated as:

q = M_secondary / M_primary

The implementation identifies the primary as the more massive black hole.

### 2.4 Schwarzschild Radius

The Schwarzschild radius is:

Rs = 2GM / c²

Where:
- G = Gravitational constant.
- M = Black hole mass in kilograms.
- c = Speed of light in vacuum.

Solar masses are converted into kilograms before calculation.

---

## 3. Module 02: Binary Black Hole Merger Simulation

The merger simulation represents three simplified phases:

1. Inspiral.
2. Merger.
3. Ringdown.

### 3.1 Radiated Mass

The model assumes that 5% of the initial total mass is radiated.

M_radiated = 0.05 × M_total

### 3.2 Final Mass

The final black hole mass is:

M_final = M_total - M_radiated

### 3.3 Total Duration

The total simulation duration is:

T_total = T_inspiral + T_merger + T_ringdown

The phase durations are illustrative educational parameters, not predictions from numerical relativity.

---

## 4. Module 03: Gravitational Wave Signal Generation

The signal generator creates a synthetic time-series waveform.

### 4.1 Time Sampling

The number of samples is determined by:

N = (Duration / TimeStep) + 1

The timestamp of sample i is:

t(i) = i × Δt

Where:
- Δt = Time step.
- i = Sample index.

### 4.2 Sampling Frequency

The sampling frequency is:

fs = 1 / Δt

### 4.3 Nyquist Frequency

The Nyquist frequency is:

fN = fs / 2

### 4.4 Synthetic Waveform

The generator models a simplified chirp signal.

Its frequency increases during the inspiral and merger phases.

The signal amplitude increases toward the merger and subsequently decays during ringdown.

The ringdown amplitude follows an exponential decay model:

A(t) = A0 × exp(-k × τ)

Where:
- A0 = Initial ringdown amplitude.
- k = Decay constant.
- τ = Time elapsed during ringdown.

The generated strain is stored alongside its corresponding timestamps.

This is an educational waveform model, not a complete physical solution to the Einstein field equations.

---

## 5. Module 04: Statistical Signal Analysis

The statistics module calculates descriptive properties of the generated strain signal.

Let the signal samples be:

x1, x2, x3, ..., xN

### 5.1 Mean

The arithmetic mean is:

Mean = (Σ xi) / N

### 5.2 Minimum and Maximum

The minimum is the smallest signal sample.

The maximum is the largest signal sample.

### 5.3 Root Mean Square

RMS = sqrt((Σ xi²) / N)

### 5.4 Population Variance

Variance = (Σ (xi - Mean)²) / N

### 5.5 Standard Deviation

Standard Deviation = sqrt(Variance)

### 5.6 Peak Absolute Strain

Peak absolute strain is:

Peak = max(|xi|)

The algorithm also stores the index at which the peak occurs.

The module uses a two-pass calculation for population variance.

---

## 6. Module 05: Discrete Fourier Transform

The Fourier module converts the time-domain signal into its frequency-domain representation.

### 6.1 Discrete Fourier Transform

The DFT is defined as:

X(k) = Σ x(n) × exp(-j × 2πkn/N)

Where:
- x(n) = Input signal.
- X(k) = Frequency-domain representation.
- N = Number of samples.
- k = Frequency-bin index.
- j = Imaginary unit.

The implementation evaluates the real and imaginary components using cosine and sine.

Real component:

Re(X(k)) = Σ x(n) × cos(2πkn/N)

Imaginary component:

Im(X(k)) = -Σ x(n) × sin(2πkn/N)

### 6.2 Magnitude Spectrum

The normalized magnitude is:

Magnitude(k) = sqrt(Re(X(k))² + Im(X(k))²) / N

### 6.3 Frequency Resolution

Frequency resolution is:

Δf = 1 / (N × Δt)

### 6.4 Frequency Bins

The frequency represented by bin k is:

f(k) = k × Δf

### 6.5 Dominant Frequency

The algorithm searches the magnitude spectrum, excluding the DC component, to identify the frequency bin with the greatest magnitude.

The corresponding frequency is reported as the dominant frequency.

### 6.6 Computational Complexity

The direct DFT uses nested loops.

Time complexity:

O(N²)

---

## 7. Module 06: Recursive Signal Analysis

This module uses divide-and-conquer recursion to find the maximum and minimum signal amplitudes.

### 7.1 Recursive Maximum

The algorithm divides the signal range into smaller segments.

Base case:

If the segment contains one sample, return that sample.

Recursive case:

1. Divide the segment into two halves.
2. Find the maximum of the left half.
3. Find the maximum of the right half.
4. Compare both results.
5. Return the greater value.

### 7.2 Recursive Minimum

The same approach is used to calculate the minimum.

Instead of selecting the greater value, the algorithm selects the smaller value.

### 7.3 Peak-to-Peak Amplitude

Peak-to-peak amplitude is:

A_pp = A_max - A_min

### 7.4 Computational Complexity

The recursive algorithm examines every sample.

Time complexity:

O(N)

Recursion depth:

O(log N)

The algorithm uses additional stack space for recursive function calls.

---

## 8. Module 07: Gravitational Wave Event Detection

The event detector identifies signal regions whose absolute strain reaches or exceeds a specified threshold.

### 8.1 Threshold Condition

A sample is considered above threshold when:

|x(i)| >= Threshold

### 8.2 Event Identification

The algorithm:

1. Iterates through the signal samples.
2. Checks the absolute amplitude against the threshold.
3. Records the start index when an event begins.
4. Tracks the peak amplitude and its index.
5. Records the end index when the signal falls below threshold.
6. Calculates event duration.

### 8.3 Event Duration

Duration = End Time - Start Time

### 8.4 Event Separation

Consecutive above-threshold samples belong to the same event.

A below-threshold sample terminates the current event.

Consequently, oscillatory signals may produce multiple separate threshold crossings.

These events are threshold excursions, not necessarily separate astrophysical merger events.

---

## 9. Numerical Validation

The implementation validates important numerical inputs before performing calculations.

Examples include:

- Checking for null pointers.
- Checking finite numerical values.
- Validating positive masses.
- Validating positive time steps.
- Checking sample-count limits.
- Checking timestamp consistency.
- Validating positive detection thresholds.

Invalid inputs cause the relevant operation to fail rather than proceeding with unreliable calculations.

---

## 10. Summary

The project combines fundamental programming concepts with introductory numerical methods.

The implemented techniques include:

- Algebraic calculations.
- Time-series generation.
- Statistical analysis.
- Discrete Fourier Transform.
- Divide-and-conquer recursion.
- Threshold-based event detection.

These algorithms provide an educational foundation for understanding computational gravitational-wave signal analysis.

---

**Project:** GW-Analyzer Academic Edition  
**Language:** C++17  
**Document:** Algorithm Design and Mathematical Foundations

