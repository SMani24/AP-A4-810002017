#ifndef UTCAB_CHARGING_STATION_H
#define UTCAB_CHARGING_STATION_H

#include "Point.h"

#include <cstddef>
#include <map>
#include <string>

using namespace std;

class ChargingStation {
public:
    ChargingStation(const string& name, Point position, size_t capacity);

    Point getPosition() const;
    bool hasFreePort() const;
    void reservePort(int carId);

private:
    enum PortStatus {
        Reserved
    };

    string name;
    Point position;
    size_t capacity;
    map<int, PortStatus> ports;
};

#endif
