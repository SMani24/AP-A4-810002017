#include "Csv.h"

#include <fstream>
#include <iostream>
#include <vector>

using namespace std;

namespace {

const char separator = ',';
const char quote = '"';
const char carriageReturn = '\r';

namespace UserColumn {
    const int username = 0;
    const int balance = 1;
    const int maxDebt = 2;
}

namespace CarColumn {
    const int id = 0;
    const int model = 1;
    const int x = 2;
    const int y = 3;
    const int battery = 4;
    const int consumption = 5;
}

namespace StationColumn {
    const int id = 0;
    const int name = 1;
    const int x = 2;
    const int y = 3;
    const int capacity = 4;
}

bool openCsv(ifstream& file, const string& path) {
    file.open(path);
    if (!file) {
        cerr << "Cannot open file: " << path << '\n';
        return false;
    }
    string header;
    getline(file, header);
    return true;
}

vector<string> splitCsvRow(string line) {
    if (!line.empty() && line.back() == carriageReturn) {
        line.pop_back();
    }

    vector<string> fields(1);
    bool quoted = false;
    for (size_t index = 0; index < line.size(); ++index) {
        char character = line[index];
        if (character == quote) {
            if (quoted && index + 1 < line.size() && line[index + 1] == quote) {
                fields.back() += quote;
                ++index;
            } else {
                quoted = !quoted;
            }
        } else if (character == separator && !quoted) {
            fields.push_back("");
        } else {
            fields.back() += character;
        }
    }
    return fields;
}

bool loadUsers(UTCab& cab, const string& path) {
    ifstream file;
    if (!openCsv(file, path)) {
        return false;
    }
    string line;
    while (getline(file, line)) {
        const vector<string> row = splitCsvRow(line);
        const User user(stoll(row[UserColumn::balance]), stoll(row[UserColumn::maxDebt]));
        cab.addUser(row[UserColumn::username], user);
    }
    return true;
}

bool loadCars(UTCab& cab, const string& path) {
    ifstream file;
    if (!openCsv(file, path)) {
        return false;
    }
    string line;
    while (getline(file, line)) {
        const vector<string> row = splitCsvRow(line);
        const Point position{stoi(row[CarColumn::x]), stoi(row[CarColumn::y])};
        const Car car(row[CarColumn::model], position, stold(row[CarColumn::battery]),
                      stold(row[CarColumn::consumption]));
        cab.addCar(stoi(row[CarColumn::id]), car);
    }
    return true;
}

bool loadStations(UTCab& cab, const string& path) {
    ifstream file;
    if (!openCsv(file, path)) {
        return false;
    }
    string line;
    while (getline(file, line)) {
        const vector<string> row = splitCsvRow(line);
        const Point position{stoi(row[StationColumn::x]), stoi(row[StationColumn::y])};
        const ChargingStation station(row[StationColumn::name], position,
                                      stoull(row[StationColumn::capacity]));
        cab.addStation(stoi(row[StationColumn::id]), station);
    }
    return true;
}

}

bool loadCsvFiles(UTCab& cab, const string& usersPath, const string& carsPath,
                  const string& stationsPath) {
    return loadUsers(cab, usersPath) && loadCars(cab, carsPath) && loadStations(cab, stationsPath);
}
