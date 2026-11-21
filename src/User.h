#ifndef UTCAB_USER_H
#define UTCAB_USER_H

class User {
public:
    User(long long balance, long long maxDebt);

    void chargeWallet(long long amount);
    long long getCredit() const;
    long long getDebt() const;

private:
    long long balance;
    long long maxDebt;
};

#endif
