#ifndef ITUNIT_H
#define ITUNIT_H
#include "TicketLists.h"
#include "Tech_PriQueue.h"
#include "Busy_PriQueue.h"
#include "ServiceConfig.h"
#include "SR_Queues.h"

class ITUnit{
    private:
    UR_PriQueue urgentTickets;
    SR_Queue specialistTickets;
    NR_Queue normalTickets;
    
    Tech_PriQueue availableST;
    Tech_PriQueue availableGT;

    Config_Queue* config;

    bool assignOneTicket(
        Ticket* ticket,
        Tech_PriQueue& availableTechs,
        int currentTime,
        Busy_PriQueue& busyTechs

    );
    public:
    ITUnit(){}

    UR_PriQueue& getUR(){
        return urgentTickets;
    }
    SR_Queue& getSR(){
        return specialistTickets;
    }
    NR_Queue& getNR(){
        return normalTickets;
    }
    Tech_PriQueue& getFreeST(){
        return availableST;
    }
    Tech_PriQueue& getFreeGT(){
        return availableGT;
    }
};
#endif