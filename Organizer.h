#ifndef ORGANIZER_H
#define ORGANIZER_H

// Organizer  (owner: M4)
// Loads the input file, owns the lists that are not inside ITUnit,
// and runs the Phase 1.2 random simulation.
#include <iostream>
#include <fstream>
#include <string>
#include "Queue.h"          // Queue<T> (lab structure)
#include "Ticket.h"
#include "Technician.h"
#include "Location.h"
#include "CancelRecord.h"
#include "ServiceConfig.h"
#include "UI.h"
#include "TicketLists.h"    // UR_PriQueue, Completed_PriQueue, NR_Queue
#include "Tech_PriQueue.h"
#include "Busy_PriQueue.h"
#include "ITUnit.h"         // waiting UR/SR/NR + free ST/GT lists
using namespace std;

class Organizer{
    private:
    UI ui;
    ITUnit unit;

    Queue<Ticket*> allRequests;        // loader fills it, distributeRequests() empties it
    Queue<CancelRecord> cancellations; // loaded, not used by the Phase 1.2 simulator
    Queue<Technician*> allTechs;       // roster: the ONLY owner of technicians
    Queue<ServiceConfig> config;       // row i = problem code i
    Busy_PriQueue busy;
    Completed_PriQueue completed;
    Queue<Ticket*> cancelled;

    Location* locations;               // index 1..L
    int L;
    int totalRequests;
    int timestep;

    // move a ticket to the Finished list (same pointer, no copy)
    void finishTicket(Ticket* t){
        t->setStatus("Completed");
        t->setFinishTime(timestep);
        completed.enqueue(t);
    }

    public:
    Organizer(){
        locations = nullptr;
        L = 0;
        totalRequests = 0;
        timestep = 0;
    }

    // Tickets are deleted from the list they end up in.
    // Technicians are deleted ONLY through allTechs (free/busy lists just borrow them).
    ~Organizer(){
        Ticket* t = nullptr;
        while (completed.dequeue(t)) delete t;
        while (cancelled.dequeue(t)) delete t;
        while (unit.getUR().dequeue(t)) delete t;
        while (unit.getSR().dequeue(t)) delete t;
        while (unit.getNR().dequeue(t)) delete t;
        while (allRequests.dequeue(t)) delete t;

        Technician* tech = nullptr;
        while (allTechs.dequeue(tech)) delete tech;

        delete[] locations;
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


    bool loadFile(string filename){
        ifstream in(filename.c_str());
        if (!in.is_open()){
            cout << "Error: cannot open file " << filename << endl;
            return false;
        }

        //LID
        if (!(in >> L) || L < 0) return false;
        locations = new Location[L + 1];
        for (int i = 1; i <= L; i++){
            string name;
            if (!(in >> name)) return false;
            locations[i].setLID(i);
            locations[i].setName(name);
        }

        int K; //PC
        if (!(in >> K) || K < 0) return false;
        for (int i = 1; i <= K; i++){
            char category;
            int dur;
            if (!(in >> category >> dur)) return false;
            config.enqueue(ServiceConfig(category, dur));
        }

        //technicians and TID
        int stCount, gtCount;
        if (!(in >> stCount >> gtCount) || stCount < 0 || gtCount < 0) return false;
        int tid = 1;
        for (int i = 0; i < stCount; i++){
            Technician* t = new Technician(tid, "ST");
            tid++;
            allTechs.enqueue(t);              
            unit.getFreeST().enqueue(t);       
        }
        for (int i = 0; i < gtCount; i++){
            Technician* t = new Technician(tid, "GT");
            tid++;
            allTechs.enqueue(t);
            unit.getFreeGT().enqueue(t);
        }

        //read incoming support requests
        int R;
        if (!(in >> R) || R < 0) return false;
        for (int i = 0; i < R; i++){
            string type;
            int qt, rid, lid, pc, pr = 0;
            if (!(in >> type >> qt >> rid >> lid >> pc)) return false;
            if (type != "NR" && type != "SR" && type != "UR") return false;
            if (type == "UR"){
                if (!(in >> pr)) return false;
            }
            if (lid < 1 || lid > L) return false;
            if (pc < 1 || pc > K) return false;
            Ticket* t = new Ticket(type, qt, rid, lid, pc, pr);   
            allRequests.enqueue(t);
            totalRequests++;
        }

        //read cancellation records
        int C;
        if (!(in >> C) || C < 0) return false;
        for (int i = 0; i < C; i++){
            int ct, rid;
            if (!(in >> ct >> rid)) return false;
            cancellations.enqueue(CancelRecord(ct, rid));
        }
        return true;
    }


    void distributeRequests(){
        Ticket* t = nullptr;
        while (allRequests.dequeue(t)){
            if (t->getType() == "UR") unit.getUR().enqueue(t);
            else if (t->getType() == "SR") unit.getSR().enqueue(t);
            else unit.getNR().enqueue(t);
        }
    }


    void applyOperation(int r){
        Ticket* t = nullptr;
        Technician* tech = nullptr;

        if (r >= 10 && r < 20){                       
            if (unit.getUR().dequeue(t)) finishTicket(t);
        }
        else if (r >= 20 && r < 30){                  
            if (unit.getSR().dequeue(t)) finishTicket(t);
        }
        else if (r >= 30 && r < 45){                 
            if (unit.getNR().dequeue(t)) finishTicket(t);
        }
        else if (r >= 45 && r < 50){                 
            if (unit.getNR().dequeue(t)){
                t->setStatus("Cancelled");
                cancelled.enqueue(t);
            }
        }
        else if (r >= 50 && r < 60){                  
            if (unit.getFreeST().dequeue(tech)) busy.enqueue(tech);
        }
        else if (r >= 60 && r < 70){                  
            if (unit.getFreeGT().dequeue(tech)) busy.enqueue(tech);
        }
        else if (r >= 70 && r < 85){                  
            if (busy.dequeue(tech)){
                if (tech->getType() == "ST") unit.getFreeST().enqueue(tech);
                else unit.getFreeGT().enqueue(tech);
            }
        }
    }


    void runSimulation(char mode){
        if (mode == 'S') ui.printSilentStart();
        timestep = 0;
        while (completed.getCount() + cancelled.getCount() < totalRequests){
            timestep++;
            applyOperation(rand() % 100 + 1);
            if (mode == 'I'){
                ui.printState(timestep, unit.getUR(), unit.getSR(), unit.getNR(),
                              completed, cancelled);
                ui.waitForEnter();
            }
        }
        if (mode == 'S') ui.printMessage("Simulation ends.");
    }

  
    void simulatePhase1(){
        ui.printTitle();
        char mode = ui.readMode();
        string file = ui.readFileName();
        if (!loadFile(file)){
            cout << "Loading failed. Stopping." << endl;
            return;
        }
        distributeRequests();
        runSimulation(mode);
    }
};
#endif