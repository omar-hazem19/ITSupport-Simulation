// test_m3.cpp  (M3): tests for Tech_PriQueue, Busy_PriQueue, ServiceConfig/Config_Queue and ITUnit.
// Build:  g++ -Wall -Wextra -o test_m3 test_m3.cpp
#include <iostream>
#include "ITUnit.h"
#include "CancelRecord.h"
using namespace std;

void check(bool ok, const char* name){
    cout << (ok ? "PASS " : "FAIL ") << name << endl;
}

Ticket* mkTicket(string type, int qt, int rid, int pc, int pr = 0){
    return new Ticket(type, qt, rid, 1, pc, pr);
}

// service table of the official sample: row1 = B 3, row2 = B 4, row3 = H 5
void fillConfig(Config_Queue& cfg){
    cfg.addConfig(new ServiceConfig('B', 3));
    cfg.addConfig(new ServiceConfig('B', 4));
    cfg.addConfig(new ServiceConfig('H', 5));
}

void clearConfig(Config_Queue& cfg){
    ServiceConfig* c = nullptr;
    while (cfg.dequeue(c)) delete c;
}

// ---------------------------------------------------------------- Tech_PriQueue
void testTechPriQueue(){
    Tech_PriQueue q;
    Technician* t3 = new Technician(3, "GT");
    Technician* t1 = new Technician(1, "GT");
    Technician* t2 = new Technician(2, "GT");
    Technician* out = nullptr;

    check(!q.dequeue(out) && q.isEmpty(), "T6 empty free list");
    q.insert(t3); q.insert(t1); q.insert(t2);
    check(q.getCount() == 3, "T6 count is 3");
    bool ok = q.dequeue(out) && out == t1;
    ok = ok && q.dequeue(out) && out == t2;
    ok = ok && q.dequeue(out) && out == t3;
    check(ok, "T6 smallest TID first (1, 2, 3) and same pointers");
    delete t1; delete t2; delete t3;
}

// ---------------------------------------------------------------- Busy_PriQueue
void testBusyOrder(){
    Busy_PriQueue b;
    Technician* t1 = new Technician(1, "ST");
    Technician* t2 = new Technician(2, "GT");
    Technician* t3 = new Technician(3, "GT");
    Ticket* a = mkTicket("NR", 1, 11, 1);  a->setFinishTime(6);
    Ticket* c = mkTicket("NR", 1, 12, 1);  c->setFinishTime(4);
    Ticket* d = mkTicket("NR", 1, 13, 1);  d->setFinishTime(4);
    t1->assign(a); t3->assign(c); t2->assign(d);     // FT: tech1=6, tech3=4, tech2=4
    b.insert(t1); b.insert(t3); b.insert(t2);

    Technician* out = nullptr;
    bool ok = b.dequeue(out) && out == t2;           // FT 4, smaller TID
    ok = ok && b.dequeue(out) && out == t3;          // FT 4
    ok = ok && b.dequeue(out) && out == t1;          // FT 6
    check(ok, "T7 busy order: earliest FT, then smaller TID (2, 3, 1)");

    // technicians without a ticket must not crash (Phase 1.2 random test)
    Technician* n1 = new Technician(7, "ST");
    Technician* n2 = new Technician(5, "GT");
    b.insert(n1); b.insert(n2);
    ok = b.dequeue(out) && out == n2;
    ok = ok && b.dequeue(out) && out == n1;
    check(ok, "T7 technicians with no ticket: ordered by TID, no crash");

    delete a; delete c; delete d;
    delete t1; delete t2; delete t3; delete n1; delete n2;
}

void testBusyRemove(){
    Busy_PriQueue b;
    Technician* t1 = new Technician(1, "GT");
    Technician* t2 = new Technician(2, "GT");
    Technician* t3 = new Technician(3, "GT");
    Technician* t4 = new Technician(4, "ST");
    Ticket* a = mkTicket("NR", 1, 21, 1);  a->setFinishTime(5);
    Ticket* c = mkTicket("NR", 1, 22, 1);  c->setFinishTime(6);
    Ticket* d = mkTicket("NR", 1, 23, 1);  d->setFinishTime(7);
    Ticket* s = mkTicket("SR", 1, 24, 3);  s->setFinishTime(8);
    t1->assign(a); t2->assign(c); t3->assign(d); t4->assign(s);
    b.insert(t1); b.insert(t2); b.insert(t3); b.insert(t4);

    Technician* out = nullptr;
    check(b.removeByRID(22, out) && out == t2 && b.getCount() == 3, "T8 remove middle");
    check(!b.removeByRID(99, out), "T8 unknown RID returns false");
    check(!b.removeByRID(24, out) && b.getCount() == 3, "T8 SR ticket is never removed (cancel ignored)");
    check(b.removeByRID(21, out) && out == t1, "T8 remove first");
    check(b.removeByRID(23, out) && out == t3 && b.getCount() == 1, "T8 remove last");
    b.insert(t2);                                    // t2 still points to ticket 22 (FT 6)
    bool ok = b.dequeue(out) && out == t2;
    ok = ok && b.dequeue(out) && out == t4;
    check(ok, "T8 insert after removing last works, order kept (FT 6, then 8)");

    Busy_PriQueue empty;
    check(!empty.removeByRID(1, out), "T8 removeByRID on empty list");
    delete a; delete c; delete d; delete s;
    delete t1; delete t2; delete t3; delete t4;
}

// ---------------------------------------------------------------- ServiceConfig
void testConfig(){
    Config_Queue cfg;
    ServiceConfig* c = nullptr;
    check(!cfg.getConfig(1, c), "C1 empty table: any code is false");
    fillConfig(cfg);
    check(cfg.getConfig(1, c) && c->getCategory() == 'B' && c->getDuration() == 3, "C1 code 1 = B 3");
    check(cfg.getConfig(3, c) && c->getCategory() == 'H' && c->getDuration() == 5, "C1 code 3 = H 5");
    check(!cfg.getConfig(0, c) && !cfg.getConfig(4, c), "C1 codes 0 and 4 are false");
    clearConfig(cfg);
}

// ---------------------------------------------------------------- ITUnit
// Mimics what the Organizer does when a service finishes
void finishDue(Busy_PriQueue& busy, ITUnit& unit, Completed_PriQueue& done, int now){
    Technician* tech = nullptr;
    while (busy.peek(tech) && tech->getCurrentTicket()->getFinishTime() == now){
        busy.dequeue(tech);
        Ticket* t = tech->getCurrentTicket();
        t->setStatus("Completed");
        tech->finish(t->getServiceTime());
        done.enqueue(t);
        unit.addTechnician(tech);
    }
}

void testSampleMinute1(){
    Config_Queue cfg; fillConfig(cfg);
    ITUnit unit(&cfg);
    Busy_PriQueue busy;
    Technician* st1 = new Technician(1, "ST");
    Technician* gt2 = new Technician(2, "GT");
    Technician* gt3 = new Technician(3, "GT");
    unit.addTechnician(st1); unit.addTechnician(gt2); unit.addTechnician(gt3);

    Ticket* nr1 = new Ticket("NR", 1, 1, 1, 1, 0);
    Ticket* sr2 = new Ticket("SR", 1, 2, 2, 3, 0);
    Ticket* ur3 = new Ticket("UR", 1, 3, 3, 1, 9);
    unit.addTicket(nr1); unit.addTicket(sr2); unit.addTicket(ur3);
    check(unit.getNR().getCount() == 1 && unit.getSR().getCount() == 1 && unit.getUR().getCount() == 1,
          "A1 addTicket puts each ticket in the list of its type");

    unit.assignTickets(1, busy);

    check(ur3->getTechID() == 2 && ur3->getAssignTime() == 1 && ur3->getStartTime() == 1 && ur3->getFinishTime() == 4,
          "A1 UR 3 -> GT 2, AT=ST=1, FT=4");
    check(sr2->getTechID() == 1 && sr2->getFinishTime() == 6, "A1 SR 2 -> ST 1, FT=6");
    check(nr1->getTechID() == 3 && nr1->getFinishTime() == 4, "A1 NR 1 -> GT 3, FT=4");
    check(ur3->getStatus() == "InService" && sr2->getStatus() == "InService" && nr1->getStatus() == "InService",
          "A1 status is InService");
    check(gt2->getCurrentTicket() == ur3 && st1->getCurrentTicket() == sr2 && gt3->getCurrentTicket() == nr1,
          "A1 technicians point to the SAME ticket objects");
    check(unit.getUR().isEmpty() && unit.getSR().isEmpty() && unit.getNR().isEmpty(), "A1 waiting lists are empty");
    check(unit.getFreeST().isEmpty() && unit.getFreeGT().isEmpty() && busy.getCount() == 3, "A1 free lists empty, 3 busy");

    Technician* out = nullptr;
    bool ok = busy.dequeue(out) && out == gt2;
    ok = ok && busy.dequeue(out) && out == gt3;
    ok = ok && busy.dequeue(out) && out == st1;
    check(ok, "A1 busy order: FT 4 (tech 2), FT 4 (tech 3), FT 6 (tech 1)");

    delete nr1; delete sr2; delete ur3; delete st1; delete gt2; delete gt3;
    clearConfig(cfg);
}

void testUrPools(){
    Config_Queue cfg; fillConfig(cfg);
    ITUnit unit(&cfg);
    Busy_PriQueue busy;
    Technician* st1 = new Technician(1, "ST");
    Technician* gt2 = new Technician(2, "GT");
    unit.addTechnician(st1); unit.addTechnician(gt2);
    Ticket* u1 = new Ticket("UR", 1, 31, 1, 1, 5);
    Ticket* u2 = new Ticket("UR", 1, 32, 1, 1, 4);
    Ticket* u3 = new Ticket("UR", 1, 33, 1, 1, 3);
    unit.addTicket(u3); unit.addTicket(u1); unit.addTicket(u2);

    unit.assignTickets(1, busy);
    check(u1->getTechID() == 2, "A4 highest PR UR takes the GT first");
    check(u2->getTechID() == 1, "A4 next UR takes the ST when no GT is left");
    check(u3->getStatus() == "Waiting" && unit.getUR().getCount() == 1, "A4 third UR stays waiting");

    delete u1; delete u2; delete u3; delete st1; delete gt2;
    clearConfig(cfg);
}

void testEligibility(){
    Config_Queue cfg; fillConfig(cfg);
    {   // only an ST is free: NR must wait, SR is served, a waiting SR never blocks an NR
        ITUnit unit(&cfg);
        Busy_PriQueue busy;
        Technician* st1 = new Technician(1, "ST");
        unit.addTechnician(st1);
        Ticket* nr = new Ticket("NR", 1, 41, 1, 1, 0);
        unit.addTicket(nr);
        unit.assignTickets(1, busy);
        check(nr->getStatus() == "Waiting" && unit.getNR().getCount() == 1 && busy.isEmpty(),
              "A7 NR never uses an ST");
        Ticket* sr = new Ticket("SR", 1, 42, 1, 3, 0);
        unit.addTicket(sr);
        unit.assignTickets(1, busy);
        check(sr->getTechID() == 1 && nr->getStatus() == "Waiting", "A7 SR uses the ST, NR still waits");
        delete nr; delete sr; delete st1;
    }
    {   // only a GT is free: SR waits but the NR behind it is served
        ITUnit unit(&cfg);
        Busy_PriQueue busy;
        Technician* gt2 = new Technician(2, "GT");
        unit.addTechnician(gt2);
        Ticket* sr = new Ticket("SR", 1, 43, 1, 3, 0);
        Ticket* nr = new Ticket("NR", 1, 44, 1, 1, 0);
        unit.addTicket(sr); unit.addTicket(nr);
        unit.assignTickets(1, busy);
        check(sr->getStatus() == "Waiting" && nr->getTechID() == 2,
              "A5 waiting SR does not block an NR on a free GT");
        delete sr; delete nr; delete gt2;
    }
    clearConfig(cfg);
}

void testSmallestIdAndOrder(){
    Config_Queue cfg; fillConfig(cfg);
    ITUnit unit(&cfg);
    Busy_PriQueue busy;
    Technician* g5 = new Technician(5, "GT");
    Technician* g3 = new Technician(3, "GT");
    Technician* g4 = new Technician(4, "GT");
    unit.addTechnician(g5); unit.addTechnician(g3); unit.addTechnician(g4);
    Ticket* n1 = new Ticket("NR", 1, 51, 1, 1, 0);
    Ticket* n2 = new Ticket("NR", 1, 52, 1, 1, 0);
    unit.addTicket(n1); unit.addTicket(n2);
    unit.assignTickets(2, busy);
    check(n1->getTechID() == 3 && n2->getTechID() == 4, "A8 NR in FCFS order get the smallest IDs (3 then 4)");
    check(n1->getAssignTime() == 2 && n1->getFinishTime() == 5, "A8 AT = 2, FT = 2 + 3");
    delete n1; delete n2; delete g5; delete g3; delete g4;
    clearConfig(cfg);
}

void testNoConfig(){
    ITUnit unit;                      // no service table
    Busy_PriQueue busy;
    Technician* gt = new Technician(1, "GT");
    unit.addTechnician(gt);
    Ticket* n = new Ticket("NR", 1, 61, 1, 1, 0);
    unit.addTicket(n);
    unit.assignTickets(1, busy);
    check(n->getStatus() == "Waiting" && unit.getNR().getCount() == 1 && unit.getFreeGT().getCount() == 1 && busy.isEmpty(),
          "A9 no service table: nothing is lost or assigned");

    Config_Queue cfg; fillConfig(cfg);
    unit.setConfig(&cfg);
    unit.assignTickets(1, busy);
    check(n->getTechID() == 1, "A9 setConfig then assign works");

    Ticket* bad = new Ticket("NR", 1, 62, 1, 9, 0);      // problem code 9 does not exist
    Technician* gt2 = new Technician(2, "GT");
    unit.addTechnician(gt2);
    unit.addTicket(bad);
    unit.assignTickets(1, busy);
    check(bad->getStatus() == "Waiting" && unit.getFreeGT().getCount() == 1, "A9 unknown problem code: ticket stays waiting, technician stays free");

    delete n; delete bad; delete gt; delete gt2;
    clearConfig(cfg);
}

void testCancelInService(){
    Config_Queue cfg; fillConfig(cfg);
    ITUnit unit(&cfg);
    Busy_PriQueue busy;
    Technician* gt1 = new Technician(1, "GT");
    unit.addTechnician(gt1);
    Ticket* n = new Ticket("NR", 1, 71, 1, 2, 0);          // duration 4
    unit.addTicket(n);
    unit.assignTickets(1, busy);                            // AT = ST = 1, FT = 5

    // minute 3: accepted cancellation of the in-service NR (what the Organizer does)
    Technician* tech = nullptr;
    bool found = busy.removeByRID(71, tech);
    check(found && tech == gt1 && busy.isEmpty(), "A10 busy removeByRID finds the technician");
    n->setStatus("Cancelled");
    tech->cancel(3);                                        // credits 3 - 1 = 2 minutes
    unit.addTechnician(tech);
    check(gt1->getTotalBusyTime() == 2 && gt1->getCurrentTicket() == nullptr, "A10 busy time credited (2), technician free");
    check(unit.getFreeGT().getCount() == 1, "A10 technician is back in the free list");

    // same minute, after cancellations: the technician can take a new ticket
    Ticket* n2 = new Ticket("NR", 3, 72, 1, 1, 0);
    unit.addTicket(n2);
    unit.assignTickets(3, busy);
    check(n2->getTechID() == 1 && n2->getAssignTime() == 3, "A10 released technician is reused in the same minute");

    delete n; delete n2; delete gt1;
    clearConfig(cfg);
}

// Full run of the official sample with the minute order of the spec:
// 1 finish due services, 2 insert arrivals, 3 cancellations, 4 assign.
void testFullSample(){
    Config_Queue cfg; fillConfig(cfg);
    ITUnit unit(&cfg);
    Busy_PriQueue busy;
    Completed_PriQueue done;
    Queue<Ticket*> cancelled;
    Queue<Ticket*> requests;
    Queue<CancelRecord> cancels;

    Technician* st1 = new Technician(1, "ST");
    Technician* gt2 = new Technician(2, "GT");
    Technician* gt3 = new Technician(3, "GT");
    unit.addTechnician(st1); unit.addTechnician(gt2); unit.addTechnician(gt3);

    requests.enqueue(new Ticket("NR", 1, 1, 1, 1, 0));
    requests.enqueue(new Ticket("SR", 1, 2, 2, 3, 0));
    requests.enqueue(new Ticket("UR", 1, 3, 3, 1, 9));
    requests.enqueue(new Ticket("NR", 2, 4, 2, 1, 0));
    cancels.enqueue(CancelRecord(3, 4));

    int minute = 1;
    while (!requests.isEmpty() || !cancels.isEmpty() || !unit.getUR().isEmpty() || !unit.getSR().isEmpty()
           || !unit.getNR().isEmpty() || !busy.isEmpty()){
        finishDue(busy, unit, done, minute);                                   // 1
        Ticket* t = nullptr;
        while (requests.peek(t) && t->getQueueTime() == minute){               // 2
            requests.dequeue(t);
            unit.addTicket(t);
        }
        CancelRecord c;
        while (cancels.peek(c) && c.getCT() == minute){                        // 3
            cancels.dequeue(c);
            Technician* tech = nullptr;
            if (unit.getNR().removeByRID(c.getRID(), t)){
                t->setStatus("Cancelled");
                cancelled.enqueue(t);
            }
            else if (busy.removeByRID(c.getRID(), tech)){
                t = tech->getCurrentTicket();
                t->setStatus("Cancelled");
                tech->cancel(minute);
                cancelled.enqueue(t);
                unit.addTechnician(tech);
            }
        }
        unit.assignTickets(minute, busy);                                      // 4
        if (!(requests.isEmpty() && cancels.isEmpty() && unit.getUR().isEmpty() && unit.getSR().isEmpty()
              && unit.getNR().isEmpty() && busy.isEmpty())){
            minute++;
        }
    }

    check(minute == 6, "S1 simulation time is 6");
    check(done.getCount() == 3 && cancelled.getCount() == 1, "S1 3 completed, 1 cancelled");

    Ticket* t = nullptr;
    bool ok = done.dequeue(t) && t->getFinishTime() == 4 && t->getRequestID() == 1 && t->getWaitingTime() == 0
              && t->getStartTime() == 1 && t->getAssignTime() == 1 && t->getTechID() == 3 && t->getLocationID() == 1;
    delete t;
    ok = ok && done.dequeue(t) && t->getFinishTime() == 4 && t->getRequestID() == 3 && t->getTechID() == 2 && t->getLocationID() == 3;
    delete t;
    ok = ok && done.dequeue(t) && t->getFinishTime() == 6 && t->getRequestID() == 2 && t->getTechID() == 1 && t->getLocationID() == 2;
    delete t;
    check(ok, "S1 output rows match the spec: (4,1,TID3) (4,3,TID2) (6,2,TID1)");

    check(st1->getTotalBusyTime() == 5 && gt2->getTotalBusyTime() == 3 && gt3->getTotalBusyTime() == 3,
          "S1 busy times 5, 3, 3 (total 11)");
    check(cancelled.dequeue(t) && t->getRequestID() == 4 && t->getStatus() == "Cancelled", "S1 NR 4 was cancelled while waiting");
    delete t;
    check(unit.getFreeST().getCount() == 1 && unit.getFreeGT().getCount() == 2, "S1 every technician is available at the end");

    delete st1; delete gt2; delete gt3;
    clearConfig(cfg);
}

int main(){
    testTechPriQueue();
    testBusyOrder();
    testBusyRemove();
    testConfig();
    testSampleMinute1();
    testUrPools();
    testEligibility();
    testSmallestIdAndOrder();
    testNoConfig();
    testCancelInService();
    testFullSample();
    return 0;
}
