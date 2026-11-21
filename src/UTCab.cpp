#include "UTCab.h"

using namespace std;

void UTCab::chargeWallet(const string& username, long long amount) {
    users.at(username).chargeWallet(amount);
}

AccountReport UTCab::userReport(const string& username) const {
    const User& user = users.at(username);
    return {user.getCredit(), user.getDebt()};
}
