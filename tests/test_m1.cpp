// test_m1.cpp  (owner: M1)
// Tests Ticket, Technician, Location, CancelRecord and the UI screen.
// Every object created with new is deleted at the end (no leaks).
#include <iostream>
#include "TicketLists.h"     // UR_PriQueue, Completed_PriQueue, NR_Queue, << for Ticket*
#include "SR_Queues.h"
#include "Tech_PriQueue.h"
#include "Busy_PriQueue.h"
#include "Location.h"
#include "CancelRecord.h"
#include "UI.h"
using namespace std;

void check(bool ok, const char* name){
    cout << (ok ? "PASS " : "FAIL ") << name << endl;
}

void testTicket(){
    Ticket* t = new Ticket("NR", 2, 7, 1, 3, 0);
    check(t->getStatus() == "Waiting" && t->getAssignTime() == 0 && t->getStartTime() == 0, "M1 ticket starts waiting with AT=ST=0");
    t->setAssignTime(5);
    t->setStartTime(5);
    t->setFinishTime(9);
    check(t->getAssignTime() == 5 && t->getStartTime() == 5 && t->getFinishTime() == 9, "M1 AT/ST/FT setters");
    check(t->getWaitingTime() == 3, "M1 WT = ST - QT = 5 - 2 = 3");
    check(t->getServiceTime() == 4, "M1 service = FT - ST = 9 - 5 = 4");
    check(t->getResolutionTime() == 7, "M1 resolution = FT - QT = 9 - 2 = 7");
    check(t->getQueueTime() == 2 && t->getRequestID() == 7 && t->getProblemCode() == 3, "M1 original data unchanged");
    delete t;
}

void testTechnician(){
    Technician* g = new Technician(4, "GT");
    Ticket* t = new Ticket("NR", 1, 10, 2, 1, 0);

    check(!g->isBusy() && g->getTotalBusyTime() == 0, "M1 new technician is free");
    t->setStartTime(3);
    g->assign(t);
    check(g->isBusy() && g->getCurrentTicket() == t && t->getTechID() == 4, "M1 assign links tech <-> ticket (same pointer)");

    g->finish(5);
    check(!g->isBusy() && g->getTotalBusyTime() == 5, "M1 finish adds service time and frees tech");

    g->assign(t);          // ST = 3
    g->cancel(7);          // worked 7 - 3 = 4 minutes
    check(!g->isBusy() && g->getTotalBusyTime() == 9, "M1 cancel(7) credits 4 worked minutes");

    t->setStartTime(8);
    g->assign(t);
    g->cancel(8);          // cancelled the same minute it started: 0 credit
    check(g->getTotalBusyTime() == 9, "M1 cancel at start minute credits 0");

    g->cancel(20);         // free technician: nothing happens
    check(g->getTotalBusyTime() == 9 && !g->isBusy(), "M1 cancel on free tech is safe");

    check(g->getUtilization(18) == 50.0 && g->getUtilization(0) == 0, "M1 utilization 9/18 = 50%, total 0 -> 0");

    cout << "operator<< prints: " << g << " " << t << endl;   // expected: 4 10
    delete t;
    delete g;
}

void testLocation(){
    Location loc(2, "Lab");
    loc.addTicket();
    loc.addTicket();
    loc.addTicket();
    check(loc.getAvgWaitingTime() == 0 && loc.getAvgResolutionTime() == 0, "M1 location averages 0 when nothing completed");
    loc.addCompleted(2, 6);
    loc.addCompleted(4, 10);
    loc.addCancelled();
    check(loc.getTicketCount() == 3 && loc.getCompletedCount() == 2 && loc.getCancelledCount() == 1, "M1 location counts");
    check(loc.getAvgWaitingTime() == 3.0 && loc.getAvgResolutionTime() == 8.0, "M1 location averages");

    CancelRecord c(6, 13);
    check(c.getCT() == 6 && c.getRID() == 13, "M1 cancel record");
}

void testUIScreen(){
    UI ui;
    UR_PriQueue ur;
    SR_Queue sr;
    NR_Queue nr;
    Tech_PriQueue freeST, freeGT;
    Busy_PriQueue busy;
    Completed_PriQueue completed;
    Queue<Ticket*> cancelled;

    Ticket* t1 = new Ticket("NR", 1, 1, 1, 1, 0);
    Ticket* t2 = new Ticket("UR", 1, 2, 2, 2, 9);
    Ticket* t3 = new Ticket("UR", 2, 3, 3, 1, 5);
    Ticket* t4 = new Ticket("SR", 2, 4, 1, 3, 0);
    Ticket* t5 = new Ticket("NR", 3, 5, 4, 2, 0);
    Ticket* t6 = new Ticket("NR", 3, 6, 2, 1, 0);
    Technician* s1 = new Technician(1, "ST");
    Technician* g2 = new Technician(2, "GT");
    Technician* g3 = new Technician(3, "GT");

    // minute 3: t2 in service with GT 2 until 6, t1 completed at 3, t5 cancelled
    t2->setStartTime(1);
    t2->setFinishTime(6);
    g2->assign(t2);
    busy.enqueue(g2);
    freeST.enqueue(s1);
    freeGT.enqueue(g3);
    ur.enqueue(t3);
    sr.enqueue(t4);
    nr.enqueue(t6);
    t1->setFinishTime(3);
    completed.enqueue(t1);
    cancelled.enqueue(t5);

    ui.printMinute(3, ur, sr, nr, freeST, freeGT, busy, completed, cancelled, 2);

    // empty lists
    UR_PriQueue e1;
    SR_Queue e2;
    NR_Queue e3;
    Tech_PriQueue e4, e5;
    Busy_PriQueue e6;
    Completed_PriQueue e7;
    Queue<Ticket*> e8;
    ui.printMinute(0, e1, e2, e3, e4, e5, e6, e7, e8, 0);

    // lists only borrow the pointers, so we delete the objects once here
    delete t1; delete t2; delete t3; delete t4; delete t5; delete t6;
    delete s1; delete g2; delete g3;
}

int main(){
    testTicket();
    testTechnician();
    testLocation();
    testUIScreen();
    return 0;
}
