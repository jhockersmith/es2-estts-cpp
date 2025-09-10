#include "config.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Minimal stub loader: just sets defaults, ignores the actual JSON file
bool load_config(const char *filename, Config *cfg) {
    if (!cfg) return false;

    // Set defaults
    strncpy(cfg->tle_file, "data/eaglesat.tle", sizeof(cfg->tle_file)-1);
    cfg->tle_file[sizeof(cfg->tle_file)-1] = '\0';

    cfg->observer_lat = 33.45;  // default Phoenix, AZ
    cfg->observer_lon = -112.07;
    cfg->observer_alt = 0.35;   // km
    cfg->min_elevation = 10.0;  // degrees
    cfg->time_step = 60;        // seconds

    // Optional: print notice that we're using defaults
    printf("[config] Using default config (stub)\n");

    return true;
}
