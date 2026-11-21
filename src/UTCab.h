#ifndef UTCAB_SYSTEM_H
#define UTCAB_SYSTEM_H

#include "Car.h"
#include "ChargingStation.h"
#include "User.h"

#include <map>
#include <string>

struct AccountReport {
    long long credit;
    long long debt;
};

class UTCab {
public:
    UTCab(const std::string& usersPath, const std::string& carsPath,
          const std::string& stationsPath);

    void chargeWallet(const std::string& username, long long amount);
    AccountReport userReport(const std::string& username) const;

private:
    std::map<std::string, User> users;
    std::map<int, Car> cars;
    std::map<int, ChargingStation> stations;

    void loadUsers(const std::string& path);
    void loadCars(const std::string& path);
    void loadStations(const std::string& path);
};

#endif
