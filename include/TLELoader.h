#pragma once
#include "TLE.h"
#include <vector>
#include <string>
#include <fstream>
#include <stdexcept>

class TLELoader {
public:
    static std::vector<TLE> loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file) throw std::runtime_error("Failed to open TLE file: " + filename);

        std::vector<TLE> tles;
        std::string line1, line2, name;

        while (std::getline(file, name)) {
            if (!std::getline(file, line1) || !std::getline(file, line2)) break;
            tles.emplace_back(line1, line2);
        }
        return tles;
    }
};
