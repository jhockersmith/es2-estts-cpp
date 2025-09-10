#include <iostream>
#include <vector>
#include <ctime>
#include <iomanip>
#include "Satellite.h"
#include "Observer.h"
#include "PassInfo.h"

// ----------------- Utility -----------------
std::tm utcToLocal(std::time_t t, int offsetHours = -7) {
    t += offsetHours * 3600;
    std::tm tmVal{};
#ifdef _WIN32
    gmtime_s(&tmVal, &t);
#else
    gmtime_r(&t, &tmVal);
#endif
    return tmVal;
}

std::string formatTime(std::time_t t) {
    std::tm tmVal = *std::gmtime(&t);
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tmVal);
    return std::string(buf);
}

std::time_t makeUTC(int year, int mon, int day, int hr, int min, int sec) {
    std::tm t = {};
    t.tm_year = year - 1900;
    t.tm_mon  = mon - 1;
    t.tm_mday = day;
    t.tm_hour = hr;
    t.tm_min  = min;
    t.tm_sec  = sec;
#ifdef _WIN32
    return _mkgmtime(&t);
#else
    return timegm(&t);
#endif
}

// ----------------- Main -----------------
int main() {
    try {
        Satellite sat("data/eaglesat.tle");
        Observer obs{34.62, -112.45, 0.3};

        int numRanges;
        std::cout << "Number of date ranges to check: ";
        std::cin >> numRanges;

        for (int r = 0; r < numRanges; ++r) {
            int sy, sm, sd, sh, smin, ss;
            int ey, em, ed, eh, emin, es;
            std::cout << "Range " << (r+1) << " start (YYYY M D H M S): ";
            std::cin >> sy >> sm >> sd >> sh >> smin >> ss;
            std::cout << "Range " << (r+1) << " stop  (YYYY M D H M S): ";
            std::cin >> ey >> em >> ed >> eh >> emin >> es;
            std::cout << "Time step (seconds, default 15): ";
            int stepSec; std::cin >> stepSec;
            if (stepSec <= 0) stepSec = 15;

            std::time_t start = makeUTC(sy, sm, sd, sh, smin, ss);
            std::time_t stop  = makeUTC(ey, em, ed, eh, emin, es);

            std::vector<PassInfo> passes = sat.computePasses(obs, start, stop, stepSec);

            std::cout << "\nFound " << passes.size() << " passes for range " << (r+1) << ":\n";
            for (size_t i = 0; i < passes.size(); ++i) {
                std::tm aosLocal = utcToLocal(passes[i].aos);
                std::tm losLocal = utcToLocal(passes[i].los);
                std::cout << "Pass " << (i+1) << ":\n";
                std::cout << "  AOS UTC: " << formatTime(passes[i].aos)
                          << "  Local: " << std::put_time(&aosLocal, "%Y-%m-%d %H:%M:%S") << "\n";
                std::cout << "  LOS UTC: " << formatTime(passes[i].los)
                          << "  Local: " << std::put_time(&losLocal, "%Y-%m-%d %H:%M:%S") << "\n";
                std::cout << "  Max Elev: " << passes[i].max_elev << " deg\n";
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
