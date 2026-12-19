#ifndef TECHNICIAN_H
#define TECHNICIAN_H
#include <iostream>
#include <string>
#include "Ticket.h"
using namespace std;

// Technician (owner: M1)
// Created ONCE with new by the Organizer; lists only hold pointers to it.
// A technician is linked to the ticket it is handling (currentTicket).
class Technician{
private:
    int TID;               // technician ID
    string type;           // "ST" (specialist) or "GT" (general)
    Ticket* currentTicket; // ticket being served now (nullptr = free)
    int totalBusyTime;     // total minutes spent serving tickets

public:
    Technician(int id, string t){
        TID = id;
        type = t;
        currentTicket = nullptr;
        totalBusyTime = 0;
    }

    int getTID() const{
        return TID;
    }

    string getType() const{
        return type;
    }

    int getTotalBusyTime() const{
        return totalBusyTime;
    }

    Ticket* getCurrentTicket() const{
        return currentTicket;
    }

    void setCurrentTicket(Ticket* t){
        currentTicket = t;
    }

    // true while the technician is serving a ticket
    bool isBusy() const{
        return currentTicket != nullptr;
    }

    // ---------- Appendix A: assign / complete / cancel ----------

    // Start handling a ticket: link both ways (technician -> ticket, ticket -> technician ID)
    void assign(Ticket* t){
        currentTicket = t;
        if (t != nullptr){
            t->setTechID(TID);
        }
    }

    // Service completed: add the service minutes to the busy time and become free
    void finish(int serviceTime){
        if (serviceTime > 0){
            totalBusyTime = totalBusyTime + serviceTime;
        }
        currentTicket = nullptr;
    }

    // In-service NR ticket cancelled at minute currentTime:
    // the technician gets credit for the minutes already worked (currentTime - ST),
    // then becomes free.
    void cancel(int currentTime){
        if (currentTicket != nullptr){
            int worked = currentTime - currentTicket->getStartTime();
            if (worked > 0){
                totalBusyTime = totalBusyTime + worked;
            }
        }
        currentTicket = nullptr;
    }

    // Old Phase 1 version (kept so old calls still compile): releases with NO busy-time credit.
    // In Phase 2 call cancel(currentTime) instead.
    void cancel(){
        currentTicket = nullptr;
    }

    // Utilization in percent: busy time / total simulation time * 100
    double getUtilization(int totalTime) const{
        if (totalTime <= 0){
            return 0.0;
        }
        return totalBusyTime * 100.0 / totalTime;
    }
};

// Prints the technician ID (Appendix A allows overloading << for this)
inline ostream& operator<<(ostream& os, Technician* t){
    if (t == nullptr){
        os << "none";
    }
    else{
        os << t->getTID();
    }
    return os;
}

#endif