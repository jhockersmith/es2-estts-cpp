#include "TLE.h"
#include <fstream>
#include <stdexcept>

std::vector<TLE> loadTLEFile(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Failed to open TLE file: " + path);

    std::vector<TLE> tles;
    std::string line;
    TLE tle{};
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        if (line[0] == '1') tle.line1 = line;
        else if (line[0] == '2') {
            tle.line2 = line;
            tles.push_back(tle);
            tle = TLE{};
        }
    }
    return tles;
}
