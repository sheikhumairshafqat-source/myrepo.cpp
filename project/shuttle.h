#ifndef SHUTTLE_H
#define SHUTTLE_H

#include <string>
using namespace std;

class Shuttle {
private:
    string shuttleID;
    string route;
    int capacity;        
    int passengerCount;  

public:
    Shuttle(string id, string routeName, int cap);

    bool hasSeat() const;        
    bool addPassenger();         
    void resetTrip();            

    string getID() const { return shuttleID; }
    string getRoute() const { return route; }
    int getCapacity() const { return capacity; }
    int getPassengerCount() const { return passengerCount; }

    void display() const;
};

#endif
