#include <iostream>
#include "pass.h"
#include "prepaid.h"
#include "term.h"
#include "shuttle.h"
#include "coordinator.h"
using namespace std;


// ====================== RidePass ======================
RidePass::RidePass(string id, string name) {
    passID = id;
    studentName = name;
    isActive = true;
}

// ====================== PrepaidPass ======================
PrepaidPass::PrepaidPass(string id, string name, double bal, double cost)
    : RidePass(id, name) {
    balance = bal;
    rideCost = cost;
}

void PrepaidPass::addMoney(double amount) {
    if (amount > 0) {
        balance += amount;
        cout << "Rs. " << amount << " added. New balance: Rs. " << balance << endl;
    } else {
        cout << "Invalid amount." << endl;
    }
}

bool PrepaidPass::canBoard(string todayDate) {
    // todayDate is not needed for a prepaid pass
    return isActive && balance >= rideCost;
}

void PrepaidPass::recordRide() {
    if (balance >= rideCost) {
        balance -= rideCost;
        cout << "Ride recorded. Rs. " << rideCost << " deducted. Balance left: Rs. "
             << balance << endl;
    } else {
        cout << "Not enough balance!" << endl;
    }
}

// ====================== TermPass ======================
TermPass::TermPass(string id, string name, string expDate)
    : RidePass(id, name) {
    expiryDate = expDate;
    ridesTaken = 0;
}

bool TermPass::canBoard(string todayDate) {
    // YYYY-MM-DD strings compare correctly in alphabetical order
    return isActive && todayDate <= expiryDate;
}

void TermPass::recordRide() {
    ridesTaken++;
    cout << "Ride recorded. Total rides on this term pass: " << ridesTaken << endl;
}

// ====================== Shuttle ======================
Shuttle::Shuttle(string id, string routeName, int cap) {
    shuttleID = id;
    route = routeName;
    capacity = cap;
    passengerCount = 0;
}

bool Shuttle::hasSeat() const {
    return passengerCount < capacity;
}

bool Shuttle::addPassenger() {
    if (!hasSeat()) {
        return false;
    }
    passengerCount++;
    return true;
}

void Shuttle::resetTrip() {
    passengerCount = 0;
}

void Shuttle::display() const {
    cout << "Shuttle " << shuttleID << " (" << route << "): "
         << passengerCount << "/" << capacity << " seats used" << endl;
}

// ====================== ServiceCoordinator ======================
ServiceCoordinator::ServiceCoordinator() {
    totalBoarded = 0;
    totalDenied = 0;
}

void ServiceCoordinator::addPass(RidePass* pass) {
    if (pass != nullptr) {
        passes.push_back(pass);
    }
}

void ServiceCoordinator::addShuttle(Shuttle* shuttle) {
    if (shuttle != nullptr) {
        shuttles.push_back(shuttle);
    }
}

RidePass* ServiceCoordinator::findPass(string passID) {
    for (size_t i = 0; i < passes.size(); i++) {
        if (passes[i]->getID() == passID) {
            return passes[i];
        }
    }
    return nullptr;
}

Shuttle* ServiceCoordinator::findShuttle(string shuttleID) {
    for (size_t i = 0; i < shuttles.size(); i++) {
        if (shuttles[i]->getID() == shuttleID) {
            return shuttles[i];
        }
    }
    return nullptr;
}

bool ServiceCoordinator::boardStudent(string passID, string shuttleID, string todayDate) {
    RidePass* pass = findPass(passID);
    if (pass == nullptr) {
        cout << "[DENIED] Pass " << passID << " not found." << endl;
        totalDenied++;
        return false;
    }

    Shuttle* shuttle = findShuttle(shuttleID);
    if (shuttle == nullptr) {
        cout << "[DENIED] Shuttle " << shuttleID << " not found." << endl;
        totalDenied++;
        return false;
    }

    // Seat pehle check hoti hai, taake shuttle full ho to pass se paise/ride na kate
    if (!shuttle->hasSeat()) {
        cout << "[DENIED] " << pass->getName() << ": shuttle " << shuttleID
             << " is full." << endl;
        totalDenied++;
        return false;
    }

    if (!pass->canBoard(todayDate)) {
        cout << "[DENIED] " << pass->getName() << ": pass " << passID
             << " is not valid for boarding." << endl;
        totalDenied++;
        return false;
    }

    pass->recordRide();
    shuttle->addPassenger();
    totalBoarded++;
    cout << "[BOARDED] " << pass->getName() << " on shuttle " << shuttleID << endl;
    return true;
}

bool ServiceCoordinator::startNewTrip(string shuttleID) {
    Shuttle* shuttle = findShuttle(shuttleID);
    if (shuttle == nullptr) {
        cout << "Shuttle " << shuttleID << " not found." << endl;
        return false;
    }
    shuttle->resetTrip();
    cout << "New trip started for shuttle " << shuttleID << endl;
    return true;
}

void ServiceCoordinator::printSummary() const {
    cout << "\n===== Service Summary =====" << endl;
    for (size_t i = 0; i < shuttles.size(); i++) {
        shuttles[i]->display();
    }
    cout << "Total boarded: " << totalBoarded << endl;
    cout << "Total denied : " << totalDenied << endl;
}
