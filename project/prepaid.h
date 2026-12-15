#ifndef PREPAIDPASS_H
#define PREPAIDPASS_H

#include "pass.h"

class PrepaidPass : public RidePass {
private:
    double balance;
    double rideCost;

public:
    PrepaidPass(string id, string name, double bal, double cost);

    void addMoney(double amount);
    bool canBoard(string todayDate);
    void recordRide();
    double getBalance() const { return balance; }
};

#endif
