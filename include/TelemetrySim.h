#ifndef TELEMETRY_SIM_H
#define TELEMETRY_SIM_H

#include <time.h>

typedef struct {
    time_t timestamp;
    double battery_voltage;   // Volts
    double temperature;       // Celsius
    double signal_strength;   // dB
} TelemetryPacket;

// Initialize simulator
void init_telemetry();

// Generate next packet
TelemetryPacket generate_telemetry();

// Print a telemetry packet
void print_telemetry(const TelemetryPacket *packet);

#endif // TELEMETRY_SIM_H
