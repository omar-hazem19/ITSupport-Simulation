#ifndef TICKETLISTS_H
#define TICKETLISTS_H

#include <iostream>
#include "Ticket.h"
#include "Queue.h"
using namespace std;

inline ostream& operator<<(ostream& os, Ticket* t){
    if (t == nullptr){
        os << "none";
    }
    else{
        os << t->getRequestID();
    }
    return os;
}

class UR_PriQueue : public PriQueue<Ticket*>{
protected:
    bool isHigher(Ticket* a, Ticket* b) override{
        if (a == nullptr){
            return false;
        }
        if (b == nullptr){
            return true;
        }
        if (a->getPriority() != b->getPriority()){
            return a->getPriority() > b->getPriority();
        }
        if (a->getQueueTime() != b->getQueueTime()){
            return a->getQueueTime() < b->getQueueTime();
        }
        return a->getRequestID() < b->getRequestID();
    }
};

class Completed_PriQueue : public PriQueue<Ticket*>{
protected:
    bool isHigher(Ticket* a, Ticket* b) override{
        if (a == nullptr){
            return false;
        }
        if (b == nullptr){
            return true;
        }
        if (a->getFinishTime() != b->getFinishTime()){
            return a->getFinishTime() < b->getFinishTime();
        }
        return a->getRequestID() < b->getRequestID();
    }
};

class NR_Queue : public Queue<Ticket*>{
public:
    bool removeByRID(int rid, Ticket*& out){
        Node<Ticket*>* prev = nullptr;
        Node<Ticket*>* cur = front;

        while (cur != nullptr){
            if (cur->data != nullptr && cur->data->getRequestID() == rid){
                if (prev == nullptr){
                    front = cur->next;
                }
                else{
                    prev->next = cur->next;
                }
                if (cur == rear){
                    rear = prev;
                }
                out = cur->data;
                delete cur;
                count = count - 1;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }
};

#endif