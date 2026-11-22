#ifndef UTCAB_CAR_H
#define UTCAB_CAR_H

#include "Constants.h"
#include "Point.h"

#include <string>

using namespace std;

enum CarStatus {
    Idle,
    ToOrigin,
    ToDestination,
    ToStation,
    Charging
};

class Car {
public:
    Car(const string& model, Point position, long double battery, long double consumption);

    Point getPosition() const;
    long double getBattery() const;
    CarStatus getStatus() const;
    int getTripId() const;
    int getReservedStationId() const;
    long double batteryAfter(long long distance) const;
    void assignTrip(int tripId, bool reservedPort, int stationId);
    void arriveAtOrigin(Point origin);
    void arriveAtDestination(Point destination);
    void arriveAtStation(Point station);
    void finishCharging();

private:
    string model;
    Point position;
    long double battery;
    long double consumption;
    CarStatus status = CarStatus::Idle;
    int activeTripId = TripIds::none;
    bool reservedPort = false;
    int reservedStationId = 0;

    void travelTo(Point destination);
};

#endif
