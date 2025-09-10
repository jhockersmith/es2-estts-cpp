#ifndef TLE_H
#define TLE_H

#include <string>
#include <vector>

struct TLE {
    std::string line1;
    std::string line2;
};

// Load multiple TLEs from a file
std::vector<TLE> loadTLEFile(const std::string& path);

#endif
