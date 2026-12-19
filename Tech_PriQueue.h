#ifndef TECH_PRIQUEUE_H
#define TECH_PRIQUEUE_H
#include "Queue.h"
#include "Technician.h"

class Tech_PriQueue : public PriQueue<Technician*>{
protected:
    bool isHigher(Technician* a, Technician* b) override{
        if (a == nullptr){
            return false;
        }
        if (b == nullptr){
            return true;
        }
        return a->getTID() < b->getTID();
    }

public:
    void insert(Technician* t){
        enqueue(t);
    }
};

#endif