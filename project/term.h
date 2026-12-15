#ifndef TERMPASS_H
#define TERMPASS_H

#include "pass.h"

class TermPass : public RidePass {
private:
    string expiryDate; 
    int ridesTaken;

public:
    TermPass(string id, string name, string expDate);
    int getRidesTaken() const { return ridesTaken; }
    bool canBoard(string todayDate);
    void recordRide();
};

#endif
