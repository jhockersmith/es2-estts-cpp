#include "PassInfo.h"

// Default constructor
PassInfo::PassInfo() : aos(0), los(0), max_elev(0.0) {}

// Constructor with parameters
PassInfo::PassInfo(time_t aosTime, time_t losTime, double maxElevation)
    : aos(aosTime), los(losTime), max_elev(maxElevation) {}
