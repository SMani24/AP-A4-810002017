#include "ChargingStation.h"

using namespace std;

ChargingStation::ChargingStation(const string& name, Point position, size_t capacity)
    : name(name), position(position), capacity(capacity) {}

Point ChargingStation::getPosition() const {
    return position;
}

bool ChargingStation::hasFreePort() const {
    return ports.size() < capacity;
}

void ChargingStation::reservePort(int carId) {
    ports[carId] = Reserved;
}

void ChargingStation::occupyPort(int carId) {
    ports.at(carId) = Occupied;
}

void ChargingStation::releasePort(int carId) {
    ports.erase(carId);
}
