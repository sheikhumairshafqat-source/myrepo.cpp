#ifndef RIDEPASS_H
#define RIDEPASS_H

#include <string>
using namespace std;

class RidePass {
protected:
    string passID;
    string studentName;
    bool isActive;

public:
    RidePass(string id, string name);
    virtual ~RidePass() {}

    virtual bool canBoard(string todayDate) = 0;
    virtual void recordRide() = 0;

    void deactivate() { isActive = false; }
    string getID() const { return passID; }
    string getName() const { return studentName; }
};

#endif
