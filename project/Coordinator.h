#ifndef SERVICECOORDINATOR_H
#define SERVICECOORDINATOR_H
#include <string>
#include <vector>
#include "pass.h"
#include "shuttle.h"
using namespace std;

class ServiceCoordinator {
private:
    vector<RidePass*> passes;
    vector<Shuttle*> shuttles;
    int totalBoarded;
    int totalDenied;

    RidePass* findPass(string passID);
    Shuttle* findShuttle(string shuttleID);

public:
    ServiceCoordinator();

    void addPass(RidePass* pass);
    void addShuttle(Shuttle* shuttle);

    bool boardStudent(string passID, string shuttleID, string todayDate);

    bool startNewTrip(string shuttleID);

    int getTotalBoarded() const { return totalBoarded; }
    int getTotalDenied() const { return totalDenied; }

    void printSummary() const;
};

#endif
