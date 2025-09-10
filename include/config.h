#ifndef CONFIG_H
#define CONFIG_H

#include <stdbool.h>

// Structure for ground station configuration
typedef struct {
    char tle_file[256];
    double observer_lat;   // degrees
    double observer_lon;   // degrees
    double observer_alt;   // km
    double min_elevation;  // degrees
    int time_step;         // seconds
} Config;

// Load config.json and populate the Config struct
bool load_config(const char *filename, Config *cfg);

#endif // CONFIG_H
