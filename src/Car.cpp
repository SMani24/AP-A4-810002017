#include "Car.h"

using namespace std;

Car::Car(const string& model, Point position, long double battery, long double consumption)
    : model(model), position(position), battery(battery), consumption(consumption) {}

Point Car::getPosition() const {
    return position;
}

long double Car::getBattery() const {
    return battery;
}

CarStatus Car::getStatus() const {
    return status;
}

int Car::getTripId() const {
    return activeTripId;
}

int Car::getReservedStationId() const {
    return reservedStationId;
}

long double Car::batteryAfter(long long distance) const {
    return battery - distance * consumption;
}

void Car::assignTrip(int tripId, bool reservedPort, int stationId) {
    activeTripId = tripId;
    this->reservedPort = reservedPort;
    reservedStationId = stationId;
    status = CarStatus::ToOrigin;
}

void Car::arriveAtOrigin(Point origin) {
    travelTo(origin);
    status = CarStatus::ToDestination;
}

void Car::arriveAtDestination(Point destination) {
    travelTo(destination);
    activeTripId = TripIds::none;
    if (reservedPort) {
        status = CarStatus::ToStation;
    } else {
        status = CarStatus::Idle;
    }
}

void Car::arriveAtStation(Point station) {
    travelTo(station);
    status = CarStatus::Charging;
}

void Car::finishCharging() {
    battery = BatteryLevels::full;
    reservedPort = false;
    reservedStationId = 0;
    status = CarStatus::Idle;
}

void Car::travelTo(Point destination) {
    battery = batteryAfter(position.distanceTo(destination));
    position = destination;
}
