#ifndef TICKET_H
#define TICKET_H
#include <string>
using namespace std;

// Ticket (owner: M1)
// One ticket = one request from the input file.
// Created ONCE with new by the Organizer; lists only hold pointers to it.
class Ticket{
private:
    string type;     // "NR", "SR" or "UR"
    int RID;         // request ID
    int QT;          // request (queue) time
    int LID;         // location ID
    int PC;          // problem code
    int PR;          // priority (UR only, 0 for NR/SR)
    int AT;          // assignment time (when a technician took it)
    int ST;          // service start time
    int FT;          // service finish time
    int TID;         // ID of the technician handling it (0 = none)
    string status;   // "Waiting", "InService", "Completed", "Cancelled"

public:
    Ticket(string t, int qt, int rid, int lid, int pc, int pr){
        type = t;
        QT = qt;
        RID = rid;
        LID = lid;
        PC = pc;
        PR = pr;
        AT = 0;
        ST = 0;
        FT = 0;
        TID = 0;
        status = "Waiting";
    }

    // ---------- original data (never changes) ----------
    int getRequestID() const{
        return RID;
    }

    int getQueueTime() const{
        return QT;
    }

    int getPriority() const{
        return PR;
    }

    string getType() const{
        return type;
    }

    int getLocationID() const{
        return LID;
    }

    int getProblemCode() const{
        return PC;
    }

    // ---------- times recorded during the simulation ----------
    int getAssignTime() const{
        return AT;
    }

    void setAssignTime(int a){
        AT = a;
    }

    int getStartTime() const{
        return ST;
    }

    void setStartTime(int s){
        ST = s;
    }

    int getFinishTime() const{
        return FT;
    }

    void setFinishTime(int f){
        FT = f;
    }

    // ---------- status and technician link ----------
    string getStatus() const{
        return status;
    }

    void setStatus(string s){
        status = s;
    }

    void setTechID(int t){
        TID = t;
    }

    int getTechID() const{
        return TID;
    }

    // ---------- statistics helpers ----------
    // Waiting time: from the request until the service starts (WT = ST - QT)
    int getWaitingTime() const{
        return ST - QT;
    }

    // Service time: how long the technician worked on it (FT - ST)
    int getServiceTime() const{
        return FT - ST;
    }

    // Resolution time: from the request until it is finished (FT - QT)
    int getResolutionTime() const{
        return FT - QT;
    }
};

#endif