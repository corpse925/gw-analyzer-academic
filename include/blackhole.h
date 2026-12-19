#ifndef BLACKHOLE_H
#define BLACKHOLE_H

struct BlackHole {
    double massSolar;
};

struct BinarySystem {
    BlackHole primary;
    BlackHole secondary;
};

bool isValidBlackHole(const BlackHole* blackHole);
bool createBinarySystem(BinarySystem* system, double primaryMass,
                        double secondaryMass);
double calculateTotalMass(const BinarySystem* system);
double calculateMassRatio(const BinarySystem* system);
double calculateSchwarzschildRadius(const BlackHole* blackHole);
void displayBinarySystem(const BinarySystem* system);

#endif
