#include <iostream>
#include "pass.h"
#include "prepaid.h"
#include "term.h"
#include "shuttle.h"
#include "coordinator.h"
using namespace std;


int main() {
    string today = "2026-12-15";

    // ---------------- Step 1: Objects banao ----------------
    // PrepaidPass(id, naam, balance, ek ride ki qeemat)
    PrepaidPass p1("P101", "Umair", 100, 50);   // 2 rides ka balance hai
    PrepaidPass p2("P102", "Hina", 30, 50);     // balance kam hai

    // TermPass(id, naam, expiry date)
    TermPass t1("T201", "Ali", "2026-12-31");   // valid pass
    TermPass t2("T202", "Sara", "2026-11-30");  // expire ho chuka
    TermPass t3("T203", "Bilal", "2026-12-15"); // aaj hi expire ho raha hai
    TermPass t4("T204", "Zain", "2026-12-31");  // baad mein band karenge

    // Shuttle(id, route, seats)
    Shuttle s1("S1", "Campus-Gate", 3);
    Shuttle s2("S2", "City-Centre", 1);

    // ---------------- Step 2: Coordinator mein sab daalo ----------------
    ServiceCoordinator sc;
    sc.addPass(&p1);
    sc.addPass(&p2);
    sc.addPass(&t1);
    sc.addPass(&t2);
    sc.addPass(&t3);
    sc.addPass(&t4);
    sc.addShuttle(&s1);
    sc.addShuttle(&s2);

    // ---------------- Test 1: Prepaid pass ----------------
    cout << "===== Test 1: Prepaid pass (Umair) =====" << endl;

    cout << "\nUmair's 1st ride - expected: BOARDED" << endl;
    sc.boardStudent("P101", "S1", today);
    cout << "Balance = " << p1.getBalance() << " (expected 50)" << endl;

    cout << "\nUmair's 2nd ride - expected: BOARDED" << endl;
    sc.boardStudent("P101", "S1", today);
    cout << "Balance = " << p1.getBalance() << " (expected 0)" << endl;

    cout << "\nUmair's 3rd ride - expected: DENIED (balance khatam)" << endl;
    sc.boardStudent("P101", "S1", today);
    cout << "passengers in S1 = " << s1.getPassengerCount() << " (expected 2)" << endl;

    // ---------------- Test 2: addMoney ----------------
    cout << "\n===== Test 2: addMoney =====" << endl;

    cout << "\n add 100 rupees - expected: balance 100" << endl;
    p1.addMoney(100);
    cout << "Balance = " << p1.getBalance() << endl;

    cout << "\nadd -20 rupees - expected: Invalid amount, balance must be 100" << endl;
    p1.addMoney(-20);
    cout << "Balance = " << p1.getBalance() << endl;

    cout << "\n after Recharge ride - expected: BOARDED, S1 is full (3/3)" << endl;
    sc.boardStudent("P101", "S1", today);
    cout << "passengers in S1 = " << s1.getPassengerCount() << " (expected 3)" << endl;

    // ---------------- Test 3: Shuttle full ----------------
    cout << "\n===== Test 3: Shuttle full =====" << endl;

    cout << "\nAli wants to sit in S1 - expected: DENIED (shuttle full)" << endl;
    sc.boardStudent("T201", "S1", today);
    cout << "Ali's rides = " << t1.getRidesTaken() << " (expected 0)" << endl;

    // ---------------- Test 4: Nayi trip ----------------
    cout << "\n===== Test 4: Nayi trip =====" << endl;

    sc.startNewTrip("S1");
    cout << "passengers in S1 = " << s1.getPassengerCount() << " (expected 0)" << endl;

    // ---------------- Test 5: Term pass ----------------
    cout << "\n===== Test 5: Term pass =====" << endl;

    cout << "\nAli (valid pass) - expected: BOARDED" << endl;
    sc.boardStudent("T201", "S1", today);

    cout << "\nSara ( pass has expired) - expected: DENIED" << endl;
    sc.boardStudent("T202", "S1", today);

    cout << "\nBilal (pass is expire today) - expected: BOARDED" << endl;
    sc.boardStudent("T203", "S1", today);

    cout << "passengers in S1 = " << s1.getPassengerCount() << " (expected 2)" << endl;

    // ---------------- Test 6: Balance kam ----------------
    cout << "\n===== Test 6: Balance kam =====" << endl;

    cout << "\nHina ( have 30 rupees, ride is 50 rupees) - expected: DENIED" << endl;
    sc.boardStudent("P102", "S2", today);
    cout << "Hina's balance = " << p2.getBalance() << " (expected 30)" << endl;

    // ---------------- Test 7: Band kiye hue pass ----------------
    cout << "\n===== Test 7: Deactivated pass =====" << endl;

    cout << "\nZain's pass is closed - expected: DENIED" << endl;
    t4.deactivate();
    sc.boardStudent("T204", "S1", today);

    cout << "\nGive Hina 100 rupees, deactivate the pass, then try to take a ride - expected: DENIED" << endl;
    p2.addMoney(100);
    p2.deactivate();
    sc.boardStudent("P102", "S2", today);
    cout << "Hina's balance = " << p2.getBalance() << " (expected 130)" << endl;

    // ---------------- Test 8: Galat ID ----------------
    cout << "\n===== Test 8: Galat ID =====" << endl;

    cout << "\nInvalid pass ID (X999) - expected: DENIED (pass not found)" << endl;
    sc.boardStudent("X999", "S1", today);

    cout << "\nInvalid shuttle ID (S9) - expected: DENIED (shuttle not found)" << endl;
    sc.boardStudent("P101", "S9", today);
    cout << "Umair's balance = " << p1.getBalance() << " (expected 50, kuch nahi kata)" << endl;

    // ---------------- Test 9: Polymorphism ----------------
    cout << "\n===== Test 9: Polymorphism =====" << endl;

    RidePass* p = &t1;                       // Ali ka valid pass
    cout << "Ali has canBoard = " << p->canBoard(today) << " (expected 1)" << endl;

    p = &t2;                                 // Sara ka expired pass
    cout << "Sara has canBoard = " << p->canBoard(today) << " (expected 0)" << endl;

    // ---------------- Akhir mein summary ----------------
    cout << "\n===== Test 10: Final totals =====" << endl;
    sc.printSummary();
    cout << "(expected: boarded 5, denied 8)" << endl;

    return 0;
}
