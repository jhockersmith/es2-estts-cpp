#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <ctime>
#include <cstring>   // for strncpy
#include "SGP4.h"
#include "TLE.h"

// Helper to convert chrono::system_clock::time_point to year, month, day, hour, min, sec
struct DateTime {
    int year, month, day, hour, minute;
    double second;
};

DateTime toDateTime(const std::chrono::system_clock::time_point& tp) {
    std::time_t tt = std::chrono::system_clock::to_time_t(tp);
    std::tm tm{};
#if defined(_WIN32)
    localtime_s(&tm, &tt);
#else
    localtime_r(&tt, &tm);
#endif
    auto duration = tp.time_since_epoch();
    auto secs = std::chrono::duration_cast<std::chrono::seconds>(duration).count();
    auto fractional = duration - std::chrono::seconds(secs);

    return {tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday,
            tm.tm_hour, tm.tm_min,
            tm.tm_sec + std::chrono::duration<double>(fractional).count()};
}

// Load multiple TLEs from a file
std::vector<TLE> loadTLEFile(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Failed to open TLE file: " + path);

    std::vector<TLE> tles;
    std::string line;

    TLE tle{};
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        if (line[0] == '1') {
            tle.line1 = line;
        } else if (line[0] == '2') {
            tle.line2 = line;
            tles.push_back(tle);
            tle = TLE{}; // reset for next satellite
        }
    }

    return tles;
}

int main(int argc, char** argv) {
    try {
        if (argc < 2) {
            std::cerr << "Usage: passpredict <tle_file>\n";
            return 1;
        }

        auto tles = loadTLEFile(argv[1]);

        for (const auto& tle : tles) {
            elsetrec satrec{};
            double startmfe = 0.0, stopmfe = 0.0, deltamin = 0.0;

            // Copy std::string to fixed-size char arrays for SGP4
            char l1[130] = {0};
            char l2[130] = {0};
            std::strncpy(l1, tle.line1.c_str(), sizeof(l1) - 1);
            std::strncpy(l2, tle.line2.c_str(), sizeof(l2) - 1);

            // Initialize satellite record
            SGP4Funcs::twoline2rv(
                l1, l2,
                'i', 'i', 'a',
                wgs72,
                startmfe, stopmfe, deltamin,
                satrec
            );

            auto now = std::chrono::system_clock::now();
            DateTime dt = toDateTime(now);

            // Compute Julian day
            double jd, jdFrac;
            SGP4Funcs::jday_SGP4(dt.year, dt.month, dt.day, dt.hour, dt.minute, dt.second, jd, jdFrac);

            double tsince = (jd + jdFrac - satrec.jdsatepoch) * 1440.0; // minutes since epoch
            double r[3] = {0}, v[3] = {0};

            bool success = SGP4Funcs::sgp4(satrec, tsince, r, v);
            if (!success) {
                std::cerr << "Propagation failed for TLE:\n" << tle.line1 << "\n" << tle.line2 << "\n";
                continue;
            }

            std::cout << "Satellite position at "
                      << dt.year << "-" << dt.month << "-" << dt.day << " "
                      << dt.hour << ":" << dt.minute << ":" << dt.second
                      << " UTC: "
                      << "x=" << r[0] << " km, "
                      << "y=" << r[1] << " km, "
                      << "z=" << r[2] << " km\n";
        }

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
