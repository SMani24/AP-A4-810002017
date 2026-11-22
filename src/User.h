#ifndef UTCAB_USER_H
#define UTCAB_USER_H

#include "Constants.h"

class User {
public:
    User(long long balance, long long maxDebt);

    void chargeWallet(long long amount);
    long long getCredit() const;
    long long getDebt() const;
    bool canAfford(long long fare) const;
    int getTripId() const;
    void startTrip(int tripId);
    void clearTrip();
    void finishTrip(long long fare);

private:
    long long balance;
    long long maxDebt;
    int activeTripId = TripIds::none;
};

#endif
