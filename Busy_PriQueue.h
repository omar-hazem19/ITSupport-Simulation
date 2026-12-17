#ifndef BUSY_PRIQUEUE_H
#define BUSY_PRIQUEUE_H
#include "Queue.h"
#include "Technician.h"
#include "Ticket.h"

class Busy_PriQueue:public PriQueue<Technician*>{
    protected:
    bool isHigher(Technician* a, Technician* b)override{
        const int NO_TICKET = 1000000000;
        int finishA=(a->getCurrentTicket()==nullptr)? NO_TICKET 
         : a->getCurrentTicket()->getFinishTime();
        int finishB=(b->getCurrentTicket()==nullptr)? NO_TICKET 
         : b->getCurrentTicket()->getFinishTime();
        if (finishA !=finishB){
            return finishA<finishB;
        }
        return a->getTID()< b->getTID();
    }
    public:
    void insert(Technician* t){
        enqueue(t);
    }
    bool removeByRID(int rid,Technician*& t){
        Node<Technician*>* prev =nullptr;
        Node<Technician*>* cur=this->front;
        while (cur!=nullptr){
            Ticket* tk=cur->data->getCurrentTicket();
            if(tk !=nullptr && tk->getRequestID()==rid){
                if (prev==nullptr){
                    this->front=cur->next;
                }
                else{
                    prev->next=cur->next;
                }
                if(cur==this->rear){
                    this->rear=prev;
                }
                t=cur->data;
                delete cur;
                this->count--;
                return true;
            }
            prev=cur;
            cur=cur->next;
        }
        return false;
    }
};
#endif