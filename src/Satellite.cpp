#include "Satellite.h"
#include "TLE.h"
#include <fstream>
#include <stdexcept>

// Constructor: load TLEs from file
Satellite::Satellite(const std::string& tleFile) {
    std::ifstream file(tleFile);
    if (!file.is_open()) throw std::runtime_error("Failed to open TLE file: " + tleFile);

    TLE tle;
    while (std::getline(file, tle.line1)) {
        if (!std::getline(file, tle.line2)) break;
        tles.push_back(tle);
    }
}

// Placeholder computePasses
std::vector<PassInfo> Satellite::computePasses(const Observer& obs, std::time_t start, std::time_t stop, int stepSec) {
    std::vector<PassInfo> passes;
    // TODO: actual SGP4 propagation & pass detection
    return passes;
}
