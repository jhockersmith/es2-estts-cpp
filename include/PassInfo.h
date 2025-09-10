#ifndef PASSINFO_H
#define PASSINFO_H

#include <ctime>

struct PassInfo {
    time_t aos;
    time_t los;
    double max_elev;

    PassInfo();
    PassInfo(time_t aosTime, time_t losTime, double maxElevation);
};

#endif
