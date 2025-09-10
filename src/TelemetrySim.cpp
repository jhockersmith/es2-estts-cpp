#include "TelemetrySim.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void init_telemetry() {
    srand((unsigned int)time(NULL));
}

TelemetryPacket generate_telemetry() {
    TelemetryPacket packet;
    packet.timestamp = time(NULL);

    // Simulated values with some randomness
    packet.battery_voltage = 3.6 + (rand() % 40) / 100.0; // 3.6V to 4.0V
    packet.temperature = 10.0 + (rand() % 300) / 10.0;    // 10C to 40C
    packet.signal_strength = -120.0 + (rand() % 40);      // -120 to -80 dB

    return packet;
}

void print_telemetry(const TelemetryPacket *packet) {
    char timebuf[26];
    struct tm *tm_info = gmtime(&packet->timestamp);
    strftime(timebuf, 26, "%Y-%m-%d %H:%M:%S UTC", tm_info);

    printf("[TELEMETRY] %s | Battery: %.2f V | Temp: %.1f C | Signal: %.1f dB\n",
           timebuf,
           packet->battery_voltage,
           packet->temperature,
           packet->signal_strength);
}
