#ifndef ORGANIZER_H
#define ORGANIZER_H

// Organizer (owner: M4)
// Loads the input file, owns every Ticket / Technician / ServiceConfig,
// runs the deterministic Phase 2 minute loop and writes the output file.
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include "Queue.h"
#include "Ticket.h"
#include "Technician.h"
#include "Location.h"
#include "CancelRecord.h"
#include "ServiceConfig.h"
#include "UI.h"
#include "TicketLists.h"    // UR_PriQueue, Completed_PriQueue, NR_Queue
#include "Tech_PriQueue.h"
#include "Busy_PriQueue.h"
#include "ITUnit.h"
using namespace std;

class Organizer{
private:
    UI ui;
    ITUnit unit;

    Queue<Ticket*> allRequests;         // tickets not yet inserted (input order)
    Queue<CancelRecord> cancellations;  // cancellations not yet processed (input order)
    Queue<Technician*> allTechs;        // roster: the ONLY owner of technicians
    Config_Queue config;                // row i = problem code i (owns ServiceConfig*)
    Busy_PriQueue busy;
    Completed_PriQueue completed;
    Queue<Ticket*> cancelled;

    Location* locations;                // index 1..L
    int L;
    int totalRequests;
    int timestep;
    int ignoredCancellations;
    int totalSimTime;

    // ---------------------------------------------------------------
    // Frees everything exactly once. Used by the destructor, at the
    // start of loadFile, and on any load failure.
    // ---------------------------------------------------------------
    void clearData(){
        Ticket* t = nullptr;
        while (completed.dequeue(t)) delete t;
        while (cancelled.dequeue(t)) delete t;
        while (unit.getUR().dequeue(t)) delete t;
        while (unit.getSR().dequeue(t)) delete t;
        while (unit.getNR().dequeue(t)) delete t;
        while (allRequests.dequeue(t)) delete t;

        // tickets still in service are reachable ONLY through busy
        Technician* tech = nullptr;
        while (busy.dequeue(tech)){
            if (tech != nullptr && tech->getCurrentTicket() != nullptr){
                delete tech->getCurrentTicket();
                tech->setCurrentTicket(nullptr);
            }
        }

        // free lists only borrow technicians: empty them, do not delete here
        while (unit.getFreeST().dequeue(tech)) { }
        while (unit.getFreeGT().dequeue(tech)) { }

        // technicians are deleted ONLY through allTechs
        while (allTechs.dequeue(tech)) delete tech;

        CancelRecord rec;
        while (cancellations.dequeue(rec)) { }

        unit.setConfig(nullptr);
        ServiceConfig* c = nullptr;
        while (config.dequeue(c)) delete c;

        delete[] locations;
        locations = nullptr;
        L = 0;
        totalRequests = 0;
        timestep = 0;
        ignoredCancellations = 0;
        totalSimTime = 0;
    }

    bool failLoad(string message){
        cout << "Error: " << message << endl;
        clearData();
        return false;
    }

    // ---------------------------------------------------------------
    // One cancellation record (CT <= timestep)
    // ---------------------------------------------------------------
    void processCancellation(int rid){
        Ticket* t = nullptr;
        Technician* tech = nullptr;

        if (unit.getNR().removeByRID(rid, t) && t != nullptr){  // waiting NR
            t->setStatus("Cancelled");
            cancelled.enqueue(t);
            int lid = t->getLocationID();
            if (lid >= 1 && lid <= L){
                locations[lid].addCancelled();
            }
        }
        else if (busy.removeByRID(rid, tech) && tech != nullptr){ // in-service NR only
            t = tech->getCurrentTicket();
            tech->cancel(timestep);                             // credits busy minutes, frees tech
            if (t != nullptr){
                t->setStatus("Cancelled");
                cancelled.enqueue(t);
                int lid = t->getLocationID();
                if (lid >= 1 && lid <= L){
                    locations[lid].addCancelled();
                }
            }
            unit.addTechnician(tech);                           // can be reused in step 4
        }
        else{
            ignoredCancellations++;                             // SR, UR, completed, unknown id
        }
    }

    // Step 1: finish every service due at or before this minute
    void completeDueServices(){
        Technician* tech = nullptr;
        while (busy.peek(tech) && tech != nullptr && tech->getCurrentTicket() != nullptr
               && tech->getCurrentTicket()->getFinishTime() <= timestep){
            busy.dequeue(tech);
            Ticket* t = tech->getCurrentTicket();
            t->setStatus("Completed");
            tech->finish(t->getServiceTime());                  // frees the technician
            completed.enqueue(t);
            int lid = t->getLocationID();
            if (lid >= 1 && lid <= L){
                locations[lid].addCompleted(t->getWaitingTime(), t->getResolutionTime());
            }
            unit.addTechnician(tech);
        }
    }

    // Step 2: insert tickets whose QT <= timestep (rotate once, keeps input order)
    void insertArrivals(){
        int n = allRequests.getCount();
        for (int i = 0; i < n; i++){
            Ticket* t = nullptr;
            allRequests.dequeue(t);
            if (t == nullptr){
                continue;
            }
            if (t->getQueueTime() <= timestep){
                unit.addTicket(t);
            }
            else{
                allRequests.enqueue(t);
            }
        }
    }

    // Step 3: process cancellations whose CT <= timestep (rotate once)
    void processCancellations(){
        int n = cancellations.getCount();
        for (int i = 0; i < n; i++){
            CancelRecord rec;
            cancellations.dequeue(rec);
            if (rec.getCT() <= timestep){
                processCancellation(rec.getRID());
            }
            else{
                cancellations.enqueue(rec);
            }
        }
    }

    bool simulationFinished(){
        return allRequests.isEmpty() && cancellations.isEmpty() && busy.isEmpty()
            && unit.getUR().isEmpty() && unit.getSR().isEmpty() && unit.getNR().isEmpty();
    }

    int waitingCount(){
        return unit.getUR().getCount() + unit.getSR().getCount() + unit.getNR().getCount();
    }

public:
    Organizer(){
        locations = nullptr;
        L = 0;
        totalRequests = 0;
        timestep = 0;
        ignoredCancellations = 0;
        totalSimTime = 0;
    }

    Organizer(const Organizer&) = delete;
    Organizer& operator=(const Organizer&) = delete;

    ~Organizer(){
        clearData();
    }

    // accessors (no friendship, so tests can look inside)
    ITUnit& getUnit(){ return unit; }
    Completed_PriQueue& getCompleted(){ return completed; }
    Queue<Ticket*>& getCancelled(){ return cancelled; }
    Busy_PriQueue& getBusy(){ return busy; }
    Queue<Ticket*>& getAllRequests(){ return allRequests; }
    Queue<Technician*>& getAllTechs(){ return allTechs; }
    Queue<CancelRecord>& getCancellations(){ return cancellations; }
    int getTotalRequests(){ return totalRequests; }
    int getLocationCount(){ return L; }
    int getConfigCount(){ return config.getCount(); }
    int getIgnoredCancellations(){ return ignoredCancellations; }
    int getTotalSimTime(){ return totalSimTime; }

    // ---------------------------------------------------------------
    // Loading
    // ---------------------------------------------------------------
    bool loadFile(string filename){
        clearData();

        ifstream in(filename.c_str());
        if (!in.is_open()) return failLoad("cannot open file " + filename);

        // locations
        if (!(in >> L) || L < 0){ L = 0; return failLoad("bad number of locations"); }
        locations = new Location[L + 1];
        for (int i = 1; i <= L; i++){
            string name;
            if (!(in >> name)) return failLoad("bad location name");
            locations[i].setLID(i);
            locations[i].setName(name);
        }

        // problem codes: row i = code i
        int K;
        if (!(in >> K) || K < 0) return failLoad("bad number of problem codes");
        for (int i = 1; i <= K; i++){
            char category;
            int dur;
            if (!(in >> category >> dur)) return failLoad("bad problem code row");
            if ((category != 'B' && category != 'H') || dur <= 0)
                return failLoad("problem code needs category B or H and duration > 0");
            config.addConfig(new ServiceConfig(category, dur));
        }

        // technicians: STs first, then GTs, IDs 1, 2, 3, ...
        int stCount, gtCount;
        if (!(in >> stCount >> gtCount) || stCount < 0 || gtCount < 0)
            return failLoad("bad technician counts");
        int tid = 1;
        for (int i = 0; i < stCount; i++){
            Technician* tech = new Technician(tid, "ST");
            tid++;
            allTechs.enqueue(tech);
            unit.addTechnician(tech);
        }
        for (int i = 0; i < gtCount; i++){
            Technician* tech = new Technician(tid, "GT");
            tid++;
            allTechs.enqueue(tech);
            unit.addTechnician(tech);
        }

        // requests
        int R;
        if (!(in >> R) || R < 0) return failLoad("bad number of requests");
        for (int i = 0; i < R; i++){
            string type;
            int qt, rid, lid, pc, pr = 0;
            if (!(in >> type >> qt >> rid >> lid >> pc)) return failLoad("bad request row");
            if (type != "NR" && type != "SR" && type != "UR") return failLoad("unknown request type");
            if (type == "UR"){
                if (!(in >> pr)) return failLoad("missing UR priority");
            }
            if (qt < 1) return failLoad("request time must be at least 1");
            if (lid < 1 || lid > L) return failLoad("request has an invalid location");
            if (pc < 1 || pc > K) return failLoad("request has an invalid problem code");

            ServiceConfig* cfg = nullptr;
            if (!config.getConfig(pc, cfg) || cfg == nullptr)
                return failLoad("missing configuration for problem code");
            if (type == "SR" && cfg->getCategory() != 'H') return failLoad("SR must use a category H code");
            if (type != "SR" && cfg->getCategory() != 'B') return failLoad("NR/UR must use a category B code");

            Ticket* t = new Ticket(type, qt, rid, lid, pc, pr);
            allRequests.enqueue(t);
            locations[lid].addTicket();
            totalRequests++;
        }

        // cancellations: "CT RID"
        int C;
        if (!(in >> C) || C < 0) return failLoad("bad number of cancellations");
        for (int i = 0; i < C; i++){
            int ct, rid;
            if (!(in >> ct >> rid)) return failLoad("bad cancellation row");
            if (ct < 1) return failLoad("cancellation time must be at least 1");
            cancellations.enqueue(CancelRecord(ct, rid));
        }

        unit.setConfig(&config);
        return true;
    }

    // ---------------------------------------------------------------
    // Phase 2 minute loop
    // ---------------------------------------------------------------
    void runSimulation(char mode){
        if (mode == 's') mode = 'S';
        if (mode == 'i') mode = 'I';

        if (mode == 'S') ui.printSilentStart();

        timestep = 0;
        totalSimTime = 0;
        ignoredCancellations = 0;

        while (!simulationFinished()){
            timestep++;

            completeDueServices();                     // 1
            insertArrivals();                          // 2
            processCancellations();                    // 3
            unit.assignTickets(timestep, busy);        // 4
            totalSimTime = timestep;                   // 5

            if (mode == 'I'){                          // 6
                ui.printMinute(timestep, unit.getUR(), unit.getSR(), unit.getNR(),
                               unit.getFreeST(), unit.getFreeGT(), busy,
                               completed, cancelled, ignoredCancellations);
                ui.waitForEnter();
            }

            // nothing can change anymore, but some tickets can never be served
            if (allRequests.isEmpty() && cancellations.isEmpty() && busy.isEmpty()
                && waitingCount() > 0){
                ui.printMessage("Warning: some tickets cannot be served (no suitable technician). Stopping.");
                break;
            }
        }
    }

    // ---------------------------------------------------------------
    // Output file (written by the Organizer, never by the UI).
    // DEFAULT FORMAT: check the labels against the Phase 2 PDF.
    // ---------------------------------------------------------------
    bool writeOutput(string filename){
        ofstream out(filename.c_str());
        if (!out.is_open()) return false;
        out << fixed << setprecision(2);

        // completed tickets sorted by FT then RID (the list is already sorted)
        long long sumWT = 0, sumRes = 0;
        out << "FT RID QT AT ST WT TID" << endl;
        for (int i = 1; i <= completed.getCount(); i++){
            Ticket* t = nullptr;
            if (!completed.getEntry(i, t) || t == nullptr){
                continue;
            }
            out << t->getFinishTime() << " " << t->getRequestID() << " "
                << t->getQueueTime() << " " << t->getAssignTime() << " "
                << t->getStartTime() << " " << t->getWaitingTime() << " "
                << t->getTechID() << endl;
            sumWT += t->getWaitingTime();
            sumRes += t->getResolutionTime();
        }

        int done = completed.getCount();
        double avgWT = 0.0, avgRes = 0.0;
        if (done > 0){
            avgWT = static_cast<double>(sumWT) / done;
            avgRes = static_cast<double>(sumRes) / done;
        }

        out << endl;
        out << "Total requests: " << totalRequests << endl;
        out << "Completed: " << done << endl;
        out << "Cancelled: " << cancelled.getCount() << endl;
        out << "Ignored cancellations: " << ignoredCancellations << endl;
        out << "Unserved: " << waitingCount() << endl;
        out << "Average waiting time: " << avgWT << endl;
        out << "Average resolution time: " << avgRes << endl;
        out << "Total simulation time: " << totalSimTime << endl;

        out << endl << "Technicians (TID type busy utilization%)" << endl;
        for (int i = 1; i <= allTechs.getCount(); i++){
            Technician* tech = nullptr;
            if (!allTechs.getEntry(i, tech) || tech == nullptr){
                continue;
            }
            out << tech->getTID() << " " << tech->getType() << " "
                << tech->getTotalBusyTime() << " "
                << tech->getUtilization(totalSimTime) << endl;
        }

        out << endl << "Locations (LID name tickets completed cancelled avgWT avgResolution)" << endl;
        for (int i = 1; i <= L; i++){
            out << locations[i].getLID() << " " << locations[i].getName() << " "
                << locations[i].getTicketCount() << " "
                << locations[i].getCompletedCount() << " "
                << locations[i].getCancelledCount() << " "
                << locations[i].getAvgWaitingTime() << " "
                << locations[i].getAvgResolutionTime() << endl;
        }

        out.flush();
        return out.good();
    }

    void simulatePhase2(){
        ui.printTitle();
        char mode = ui.readMode();
        string inFile = ui.readFileName();
        string outFile = ui.readOutputFileName();

        if (!loadFile(inFile)){
            cout << "Loading failed. Stopping." << endl;
            return;
        }
        runSimulation(mode);
        if (writeOutput(outFile)) ui.printSimulationEnd();
        else cout << "Error: cannot write output file " << outFile << endl;
    }
};

#endif