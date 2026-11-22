#include "Csv.h"
#include "UTCab.h"

#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

namespace {

const int expectedArgumentCount = 4;
const int usersPathArgument = 1;
const int carsPathArgument = 2;
const int stationsPathArgument = 3;

namespace Commands {
    const string requestTrip = "request_trip";
    const string cancelTripRequest = "cancel_trip_request";
    const string chargeWallet = "charge_wallet";
    const string userReport = "user_report";
    const string carArrivalOrigin = "car_arrival_origin";
    const string carArrivalDestination = "car_arrival_destination";
    const string carArrivalStation = "car_arrival_station";
    const string carFullyCharged = "car_fully_charged";
}

void printUserReport(const string& username, const AccountReport& report) {
    cout << "Username: " << username << '\n'
         << "Balance: " << report.credit << '\n'
         << "Debt: " << report.debt << '\n'
         << "Status: ";
    if (report.hasCar) {
        cout << "On trip (Trip ID: " << report.tripId
             << ", Car ID: " << report.carId << ")\n";
    } else if (report.tripId != TripIds::none) {
        cout << "Waiting in queue (Trip ID: " << report.tripId << ")\n";
    } else {
        cout << "Idle\n";
    }
}

void printAssignment(const Assignment& assignment) {
    cout << "Trip " << assignment.tripId << " assigned to car " << assignment.carId << ".\n";
}

void printRequestResult(const RequestResult& result) {
    switch (result.status) {
    case AlreadyHasTrip:
        cout << "You already have a trip in the system.\n";
        break;
    case InsufficientCredit:
        cout << "There is not enough credit in your balance.\n";
        break;
    case Queued:
        cout << "Your trip with trip id " << result.tripId << " was added to the queue.\n";
        break;
    case Assigned:
        printAssignment({result.tripId, result.carId});
        break;
    }
}

void handleTripRequest(UTCab& cab, istringstream& input) {
    string username;
    Point origin;
    Point destination;
    if (input >> username >> origin.x >> origin.y >> destination.x >> destination.y) {
        printRequestResult(cab.requestTrip(username, origin, destination));
    }
}

void handleTripCancellation(UTCab& cab, istringstream& input) {
    string username;
    int tripId;
    if (!(input >> username >> tripId)) {
        return;
    }
    if (cab.cancelTripRequest(username, tripId)) {
        cout << "Trip " << tripId << " canceled successfully.\n";
    } else {
        cout << "Trip cannot be canceled.\n";
    }
}

void printCarEvent(int carId, const CarEventResult& result,
                   const string& success, const string& wrongStatus) {
    cout << "Car " << carId << ' ';
    if (result.status == CarNotFound) {
        cout << "not found.\n";
    } else if (result.status == WrongCarStatus) {
        cout << wrongStatus << '\n';
    } else {
        cout << success << '\n';
        for (const Assignment& assignment : result.assignments) {
            printAssignment(assignment);
        }
    }
}

void handleCarEvent(UTCab& cab, const string& command, istringstream& input) {
    int carId;
    if (!(input >> carId)) {
        return;
    }
    if (command == Commands::carArrivalOrigin) {
        printCarEvent(carId, cab.carArrivalOrigin(carId),
                      "arrived at origin.", "is not en route to any origin.");
    } else if (command == Commands::carArrivalDestination) {
        printCarEvent(carId, cab.carArrivalDestination(carId),
                      "arrived at destination.", "is not on any trip.");
    } else if (command == Commands::carArrivalStation) {
        printCarEvent(carId, cab.carArrivalStation(carId),
                      "arrived at charging station.", "is not en route to any charging station.");
    } else if (command == Commands::carFullyCharged) {
        printCarEvent(carId, cab.carFullyCharged(carId),
                      "is fully charged and ready for service.", "is not charging.");
    }
}

void handleCommand(UTCab& cab, const string& line) {
    istringstream input(line);
    string command;
    input >> command;

    if (command == Commands::requestTrip) {
        handleTripRequest(cab, input);
    } else if (command == Commands::cancelTripRequest) {
        handleTripCancellation(cab, input);
    } else if (command == Commands::chargeWallet) {
        string username;
        long long amount;
        if (input >> username >> amount) {
            cab.chargeWallet(username, amount);
            cout << "Credit successfully added to your balance.\n";
        }
    } else if (command == Commands::userReport) {
        string username;
        if (input >> username) {
            printUserReport(username, cab.userReport(username));
        }
    } else {
        handleCarEvent(cab, command, input);
    }
}

}

int main(int argc, char* argv[]) {
    if (argc != expectedArgumentCount) {
        cerr << "Usage: UTCab <users.csv> <cars.csv> <charging_stations.csv>\n";
        return EXIT_FAILURE;
    }

    UTCab cab;
    if (!loadCsvFiles(cab, argv[usersPathArgument], argv[carsPathArgument],
                      argv[stationsPathArgument])) {
        return EXIT_FAILURE;
    }

    string line;
    while (getline(cin, line)) {
        handleCommand(cab, line);
    }
}
