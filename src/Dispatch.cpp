#include "UTCab.h"

#include <utility>

using namespace std;

namespace {

const long long farePerUnit = 1000;

bool betterCarMatch(long long distance, long double battery, int id,
                    long long bestDistance, long double bestBattery, int bestId) {
    if (distance != bestDistance) {
        return distance < bestDistance;
    }
    if (battery != bestBattery) {
        return battery > bestBattery;
    }
    return id < bestId;
}

}

RequestResult UTCab::requestTrip(const string& username, Point origin, Point destination) {
    User& user = users.at(username);
    if (user.getTripId() != TripIds::none) {
        return {AlreadyHasTrip, TripIds::none, 0};
    }

    const long long fare = origin.distanceTo(destination) * farePerUnit;
    if (!user.canAfford(fare)) {
        return {InsufficientCredit, TripIds::none, 0};
    }

    const int tripId = nextTripId++;
    trips.insert(make_pair(tripId, Trip{username, origin, destination, fare}));
    Trip& trip = trips.at(tripId);
    user.startTrip(tripId);

    // Registering a request cannot make another waiting trip eligible.
    const DispatchChoice choice = chooseCar(trip);
    if (choice.found) {
        assignTrip(tripId, trip, choice);
        return {Assigned, tripId, choice.carId};
    }

    waitingTripIds.insert(tripId);
    return {Queued, tripId, 0};
}

bool UTCab::cancelTripRequest(const string& username, int tripId) {
    if (waitingTripIds.count(tripId) == 0 || trips.at(tripId).username != username) {
        return false;
    }

    waitingTripIds.erase(tripId);
    users.at(username).clearTrip();
    trips.erase(tripId);
    return true;
}

UTCab::StationChoice UTCab::nearestFreeStation(Point destination) const {
    StationChoice best;
    for (const pair<const int, ChargingStation>& entry : stations) {
        const int stationId = entry.first;
        const ChargingStation& station = entry.second;
        if (!station.hasFreePort()) {
            continue;
        }
        const long long distance = destination.distanceTo(station.getPosition());
        if (!best.found || distance < best.distance ||
            (distance == best.distance && stationId < best.id)) {
            best = {true, stationId, distance};
        }
    }
    return best;
}

UTCab::DispatchChoice UTCab::chooseCar(const Trip& trip) const {
    const StationChoice station = nearestFreeStation(trip.destination);
    DispatchChoice choice;
    if (!station.found) {
        return choice;
    }

    const long long tripDistance = trip.origin.distanceTo(trip.destination);
    long long bestDistance = 0;
    long double bestBattery = 0;

    for (const pair<const int, Car>& entry : cars) {
        const int carId = entry.first;
        const Car& car = entry.second;
        if (car.getStatus() != CarStatus::Idle) {
            continue;
        }
        const long long pickupDistance = car.getPosition().distanceTo(trip.origin);
        const long long destinationDistance = pickupDistance + tripDistance;
        const long double stationBattery = car.batteryAfter(destinationDistance + station.distance);
        if (stationBattery < BatteryLevels::minimum - BatteryLevels::tolerance) {
            continue;
        }

        const long double battery = car.getBattery();
        if (!choice.found || betterCarMatch(pickupDistance, battery, carId,
                                            bestDistance, bestBattery, choice.carId)) {
            bestDistance = pickupDistance;
            bestBattery = battery;
            const bool needsPort = car.batteryAfter(destinationDistance) <=
                                   BatteryLevels::chargingThreshold + BatteryLevels::tolerance;
            choice = {true, carId, needsPort, station.id};
        }
    }
    return choice;
}

void UTCab::assignTrip(int tripId, Trip& trip, const DispatchChoice& choice) {
    if (choice.reservePort) {
        stations.at(choice.stationId).reservePort(choice.carId);
    }
    cars.at(choice.carId).assignTrip(tripId, choice.reservePort, choice.stationId);
    trip.hasCar = true;
    trip.carId = choice.carId;
}

vector<Assignment> UTCab::matchWaitingTrips() {
    vector<Assignment> assignments;
    for (int tripId : waitingTripIds) {
        Trip& trip = trips.at(tripId);
        const DispatchChoice choice = chooseCar(trip);
        if (choice.found) {
            assignTrip(tripId, trip, choice);
            assignments.push_back({tripId, choice.carId});
        }
    }
    for (const Assignment& assignment : assignments) {
        waitingTripIds.erase(assignment.tripId);
    }
    return assignments;
}
