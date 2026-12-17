#ifndef TECHNICIAN_H
#define TECHNICIAN_H
#include <string>
#include "Ticket.h"
using namespace std;

class Technician{
    private:
    int TID;
    string type;
    Ticket* currentTicket;
    int totalBusyTime;

    public:
    Technician(int id, string t){
        TID= id;
        type= t;
        currentTicket = nullptr;
        totalBusyTime=0;
    }

    int getTID(){
        return TID;
    }

    string getType(){
        return type;
    }

    int getTotalBusyTime(){
        return totalBusyTime;
    }
    Ticket* getCurrentTicket(){
        return currentTicket;
    }

    void setCurrentTicket(Ticket* t){
        currentTicket = t;
    }

    void finish(int serviceTime){
        totalBusyTime = totalBusyTime + serviceTime;
        currentTicket= nullptr;
    }

    void cancel(){
        currentTicket=nullptr;
    }
};
#endif