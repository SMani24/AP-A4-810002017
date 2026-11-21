#include "UTCab.h"

#include <utility>

using namespace std;

void UTCab::addUser(const string& username, const User& user) {
    users.insert(make_pair(username, user));
}

void UTCab::addCar(int carId, const Car& car) {
    cars.insert(make_pair(carId, car));
}

void UTCab::addStation(int stationId, const ChargingStation& station) {
    stations.insert(make_pair(stationId, station));
}

void UTCab::chargeWallet(const string& username, long long amount) {
    users.at(username).chargeWallet(amount);
}

AccountReport UTCab::userReport(const string& username) const {
    const User& user = users.at(username);
    const int tripId = user.getTripId();
    if (tripId == TripIds::none) {
        return {user.getCredit(), user.getDebt(), tripId, false, 0};
    }
    const Trip& trip = trips.at(tripId);
    return {user.getCredit(), user.getDebt(), tripId, trip.hasCar, trip.carId};
}
