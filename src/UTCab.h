#ifndef UTCAB_SYSTEM_H
#define UTCAB_SYSTEM_H

#include "Car.h"
#include "ChargingStation.h"
#include "User.h"

#include <map>
#include <set>
#include <string>
#include <vector>

using namespace std;

struct AccountReport {
    long long credit;
    long long debt;
    int tripId;
    bool hasCar;
    int carId;
};

struct Assignment {
    int tripId;
    int carId;
};

enum RequestStatus {
    AlreadyHasTrip,
    InsufficientCredit,
    Queued,
    Assigned
};

struct RequestResult {
    RequestStatus status;
    int tripId;
    int carId;
};

enum CarEventStatus {
    EventAccepted,
    CarNotFound,
    WrongCarStatus
};

struct CarEventResult {
    CarEventStatus status;
    vector<Assignment> assignments;
};

class UTCab {
public:
    void addUser(const string& username, const User& user);
    void addCar(int carId, const Car& car);
    void addStation(int stationId, const ChargingStation& station);
    void chargeWallet(const string& username, long long amount);
    AccountReport userReport(const string& username) const;
    RequestResult requestTrip(const string& username, Point origin, Point destination);
    bool cancelTripRequest(const string& username, int tripId);
    CarEventResult carArrivalOrigin(int carId);
    CarEventResult carArrivalDestination(int carId);
    CarEventResult carArrivalStation(int carId);
    CarEventResult carFullyCharged(int carId);

private:
    struct Trip {
        string username;
        Point origin;
        Point destination;
        long long fare;
        bool hasCar = false;
        int carId = 0;
    };

    struct DispatchChoice {
        bool found = false;
        int carId = 0;
        bool reservePort = false;
        int stationId = 0;
    };

    struct StationChoice {
        bool found = false;
        int id = 0;
        long long distance = 0;
    };

    map<string, User> users;
    map<int, Car> cars;
    map<int, ChargingStation> stations;
    map<int, Trip> trips;
    set<int> waitingTripIds;
    int nextTripId = TripIds::first;

    StationChoice nearestFreeStation(Point destination) const;
    DispatchChoice chooseCar(const Trip& trip) const;
    void assignTrip(int tripId, Trip& trip, const DispatchChoice& choice);
    vector<Assignment> matchWaitingTrips();
    CarEventStatus checkCarStatus(int carId, CarStatus requiredStatus) const;
};

#endif
