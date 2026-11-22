#ifndef UTCAB_CONSTANTS_H
#define UTCAB_CONSTANTS_H

namespace TripIds {
    const int first = 1;
    const int none = 0;
}

namespace BatteryLevels {
    const long double minimum = 10;
    const long double chargingThreshold = 30;
    const long double full = 100;
    const long double tolerance = 1e-12L;
}

#endif
