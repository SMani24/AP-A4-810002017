#ifndef UTCAB_CAR_H
#define UTCAB_CAR_H

#include "Constants.h"
#include "Point.h"

#include <string>

using namespace std;

enum CarStatus {
    Idle,
    ToOrigin
};

class Car {
public:
    Car(const string& model, Point position, long double battery, long double consumption);

    Point getPosition() const;
    long double getBattery() const;
    CarStatus getStatus() const;
    long double batteryAfter(long long distance) const;
    void assignTrip(int tripId, bool reservedPort, int stationId);

private:
    string model;
    Point position;
    long double battery;
    long double consumption;
    CarStatus status = CarStatus::Idle;
    int activeTripId = TripIds::none;
    bool reservedPort = false;
    int reservedStationId = 0;
};

#endif
