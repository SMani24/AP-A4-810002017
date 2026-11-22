#include "User.h"

#include <algorithm>

using namespace std;

User::User(long long balance, long long maxDebt)
    : balance(balance), maxDebt(maxDebt) {}

void User::chargeWallet(long long amount) {
    balance += amount;
}

long long User::getCredit() const {
    return max(balance, 0LL);
}

long long User::getDebt() const {
    return balance < 0 ? -balance : 0;
}

bool User::canAfford(long long fare) const {
    if (balance < 0) {
        return fare <= maxDebt + balance;
    }
    return fare - balance <= maxDebt;
}

int User::getTripId() const {
    return activeTripId;
}

void User::startTrip(int tripId) {
    activeTripId = tripId;
}

void User::clearTrip() {
    activeTripId = TripIds::none;
}

void User::finishTrip(long long fare) {
    balance -= fare;
    clearTrip();
}
