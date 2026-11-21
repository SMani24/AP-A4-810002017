#ifndef UTCAB_CHARGING_STATION_H
#define UTCAB_CHARGING_STATION_H

#include "Point.h"

#include <string>
#include <utility>

class ChargingStation {
public:
    ChargingStation(std::string name, Point position, int capacity)
        : name(std::move(name)), position(position), capacity(capacity) {}

private:
    std::string name;
    Point position;
    int capacity;
};

#endif
