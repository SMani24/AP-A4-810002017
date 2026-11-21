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
