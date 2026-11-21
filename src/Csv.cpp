#include "UTCab.h"

#include <fstream>
#include <stdexcept>
#include <vector>

using namespace std;

namespace {

ifstream openCsv(const string& path) {
    ifstream file(path);
    if (!file) {
        throw runtime_error("Cannot open file: " + path);
    }
    string header;
    getline(file, header);
    return file;
}

vector<string> splitCsvRow(string line) {
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }

    vector<string> fields(1);
    bool quoted = false;
    for (size_t index = 0; index < line.size(); ++index) {
        char character = line[index];
        if (character == '"') {
            if (quoted && index + 1 < line.size() && line[index + 1] == '"') {
                fields.back() += '"';
                ++index;
            } else {
                quoted = !quoted;
            }
        } else if (character == ',' && !quoted) {
            fields.emplace_back();
        } else {
            fields.back() += character;
        }
    }
    return fields;
}

}

UTCab::UTCab(const string& usersPath, const string& carsPath,
             const string& stationsPath) {
    loadUsers(usersPath);
    loadCars(carsPath);
    loadStations(stationsPath);
}

void UTCab::loadUsers(const string& path) {
    ifstream file = openCsv(path);
    string line;
    while (getline(file, line)) {
        vector<string> row = splitCsvRow(line);
        users.try_emplace(row.at(0), stoll(row.at(1)), stoll(row.at(2)));
    }
}

void UTCab::loadCars(const string& path) {
    ifstream file = openCsv(path);
    string line;
    while (getline(file, line)) {
        vector<string> row = splitCsvRow(line);
        Point position{stoi(row.at(2)), stoi(row.at(3))};
        cars.try_emplace(stoi(row.at(0)), row.at(1), position,
                         stoi(row.at(4)), stoi(row.at(5)));
    }
}

void UTCab::loadStations(const string& path) {
    ifstream file = openCsv(path);
    string line;
    while (getline(file, line)) {
        vector<string> row = splitCsvRow(line);
        Point position{stoi(row.at(2)), stoi(row.at(3))};
        stations.try_emplace(stoi(row.at(0)), row.at(1), position, stoi(row.at(4)));
    }
}
