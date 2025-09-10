#ifndef SATELLITE_H
#define SATELLITE_H

#include <string>
#include <vector>
#include "TLE.h"
#include "Observer.h"
#include "PassInfo.h"

class Satellite {
public:
    Satellite(const std::string& tleFile);
    std::vector<PassInfo> computePasses(const Observer& obs, std::time_t start, std::time_t stop, int stepSec);

private:
    std::vector<TLE> tles;
};

#endif
