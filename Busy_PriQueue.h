#ifndef BUSY_PRIQUEUE_H
#define BUSY_PRIQUEUE_H
#include "Queue.h"
#include "Technician.h"
#include "Ticket.h"

class Busy_PriQueue : public PriQueue<Technician*>{
protected:
    bool isHigher(Technician* a, Technician* b) override{
        if (a == nullptr){
            return false;
        }
        if (b == nullptr){
            return true;
        }

        Ticket* ta = a->getCurrentTicket();
        Ticket* tb = b->getCurrentTicket();
        if (ta != nullptr && tb == nullptr){
            return true;
        }
        if (ta == nullptr && tb != nullptr){
            return false;
        }

        if (ta != nullptr && tb != nullptr){
            int finishA = ta->getFinishTime();
            int finishB = tb->getFinishTime();
            if (finishA != finishB){
                return finishA < finishB;
            }
        }
        return a->getTID() < b->getTID();
    }

public:
    void insert(Technician* t){
        enqueue(t);
    }

    bool removeByRID(int rid, Technician*& t){
        Node<Technician*>* prev = nullptr;
        Node<Technician*>* cur = this->front;
        while (cur != nullptr){
            if (cur->data != nullptr){
                Ticket* tk = cur->data->getCurrentTicket();
                if (tk != nullptr && tk->getRequestID() == rid && tk->getType() == "NR"){
                    if (prev == nullptr){
                        this->front = cur->next;
                    }
                    else{
                        prev->next = cur->next;
                    }
                    if (cur == this->rear){
                        this->rear = prev;
                    }
                    t = cur->data;
                    delete cur;
                    this->count = this->count - 1;
                    return true;
                }
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }
};

#endif