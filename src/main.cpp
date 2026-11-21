#include "UTCab.h"

#include <exception>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

namespace {

constexpr int expectedArgumentCount = 4;
constexpr int usersPathArgument = 1;
constexpr int carsPathArgument = 2;
constexpr int stationsPathArgument = 3;

void printUserReport(const string& username, const AccountReport& report) {
    cout << "Username: " << username << '\n'
         << "Balance: " << report.credit << '\n'
         << "Debt: " << report.debt << '\n'
         << "Status: Idle\n";
}

void handleCommand(UTCab& cab, const string& line) {
    istringstream input(line);
    string command;
    input >> command;

    if (command == "charge_wallet") {
        string username;
        long long amount;
        if (input >> username >> amount) {
            cab.chargeWallet(username, amount);
            cout << "Credit successfully added to your balance.\n";
        }
    } else if (command == "user_report") {
        string username;
        if (input >> username) {
            printUserReport(username, cab.userReport(username));
        }
    }
}

}

int main(int argc, char* argv[]) {
    if (argc != expectedArgumentCount) {
        cerr << "Usage: UTCab <users.csv> <cars.csv> <charging_stations.csv>\n";
        return 1;
    }

    try {
        UTCab cab(argv[usersPathArgument], argv[carsPathArgument], argv[stationsPathArgument]);
        string line;
        while (getline(cin, line)) {
            handleCommand(cab, line);
        }
    } catch (const exception& error) {
        cerr << error.what() << '\n';
        return 1;
    }
}
