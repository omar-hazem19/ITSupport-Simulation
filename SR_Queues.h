#ifndef SR_QUEUE_H
#define SR_QUEUE_H
#include "Queue.h"
#include "Ticket.h"

class SR_Queue : public Queue<Ticket*>{
};

#endif