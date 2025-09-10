#ifndef PASS_PREDICTOR_H
#define PASS_PREDICTOR_H

#include "TLE.h"
#include <ctime>

int compute_passes_sgp4(const TLE *tle,
                        const Observer *obs,
                        double min_elev_deg,
                        time_t start_time,
                        time_t stop_time,
                        int step_sec,
                        PassInfo *out_passes,
                        int max_passes);

#endif // PASS_PREDICTOR_H
