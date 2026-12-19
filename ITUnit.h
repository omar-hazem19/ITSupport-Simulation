#ifndef ITUNIT_H
#define ITUNIT_H
#include <string>
#include "Ticket.h"
#include "Technician.h"
#include "TicketLists.h"     // UR_PriQueue, NR_Queue
#include "SR_Queues.h"       // SR_Queue
#include "Tech_PriQueue.h"
#include "Busy_PriQueue.h"
#include "ServiceConfig.h"
using namespace std;

class ITUnit{
private:
    UR_PriQueue urgentTickets;
    SR_Queue specialistTickets;
    NR_Queue normalTickets;
    Tech_PriQueue availableST;
    Tech_PriQueue availableGT;
    Config_Queue* config;

    bool assignOneTicket(Ticket* ticket, Tech_PriQueue& availableTechs, int currentTime, Busy_PriQueue& busyTechs){
        if (ticket == nullptr || config == nullptr){
            return false;
        }
        ServiceConfig* cfg = nullptr;
        if (!config->getConfig(ticket->getProblemCode(), cfg) || cfg == nullptr || cfg->getDuration() <= 0){
            return false;
        }
        Technician* tech = nullptr;
        if (!availableTechs.dequeue(tech) || tech == nullptr){
            return false;
        }
        ticket->setAssignTime(currentTime);
        ticket->setStartTime(currentTime);
        ticket->setFinishTime(currentTime + cfg->getDuration());
        ticket->setStatus("InService");
        tech->assign(ticket);
        busyTechs.insert(tech);
        return true;
    }

public:
    ITUnit(){
        config = nullptr;
    }

    ITUnit(Config_Queue* cfg){
        config = cfg;
    }

    void setConfig(Config_Queue* cfg){
        config = cfg;
    }

    void addTicket(Ticket* ticket){
        if (ticket == nullptr){
            return;
        }
        string type = ticket->getType();
        if (type == "UR"){
            urgentTickets.enqueue(ticket);
        }
        else if (type == "SR"){
            specialistTickets.enqueue(ticket);
        }
        else{
            normalTickets.enqueue(ticket);
        }
    }

    void addTechnician(Technician* tech){
        if (tech == nullptr){
            return;
        }
        if (tech->getType() == "ST"){
            availableST.insert(tech);
        }
        else{
            availableGT.insert(tech);
        }
    }

    void assignTickets(int currentTime, Busy_PriQueue& busyTechs){
        Ticket* ticket = nullptr;

        while (urgentTickets.peek(ticket)){
            Tech_PriQueue* pool = nullptr;
            if (!availableGT.isEmpty()){
                pool = &availableGT;
            }
            else if (!availableST.isEmpty()){
                pool = &availableST;
            }
            else{
                break;
            }
            if (!assignOneTicket(ticket, *pool, currentTime, busyTechs)){
                break;
            }
            urgentTickets.dequeue(ticket);
        }

        while (specialistTickets.peek(ticket)){
            if (availableST.isEmpty()){
                break;
            }
            if (!assignOneTicket(ticket, availableST, currentTime, busyTechs)){
                break;
            }
            specialistTickets.dequeue(ticket);
        }

        while (normalTickets.peek(ticket)){
            if (availableGT.isEmpty()){
                break;
            }
            if (!assignOneTicket(ticket, availableGT, currentTime, busyTechs)){
                break;
            }
            normalTickets.dequeue(ticket);
        }
    }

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