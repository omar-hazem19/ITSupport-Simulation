#include <iostream>
#include "TicketLists.h"
using namespace std;

Ticket* mk(int rid, int qt, int pr = 0){
    return new Ticket(pr > 0 ? "UR" : "NR" , qt , rid , 1 , 1 , pr);
}

void check(bool ok , const char* name){
    cout<< (ok ? "PASS " : "FAIL ") << name << endl;
}

void testEmpty(){
    Ticket* t = nullptr;
    NR_Queue nr;
    UR_PriQueue ur;
    Completed_PriQueue co;

    check(!nr.dequeue(t) && !nr.peek(t) && nr.getCount() == 0, "T1 NR empty");
    check(!nr.removeByRID(1 , t) , "T1 NR removeByRID on empty");
    check(!ur.dequeue(t) && ur.getCount() == 0, "T1 UR empty");
    check(!co.dequeue(t) && co.getCount() == 0, "T1 Completed empty");    
}

void testOne(){
    UR_PriQueue q;
    Ticket* a = mk(1 , 1 , 5);
    Ticket* t = nullptr;
    q.enqueue(a);
    check(q.getCount() == 1 && !q.isEmpty() , "T2 count after enqueue");
    check(q.dequeue(t) && t == a , "T2 same pointer returned");
    check(q.getCount() == 0 && q.isEmpty() , "T2 empty after dequeue");
    delete a;
}

void testFIFO(){
    Queue<Ticket*>q;
    for (int i = 1 ; i <= 3  ; i = i + 1){
        q.enqueue(mk(i , i));
    }
    Ticket* t = nullptr;
    bool ok = true;
    for (int i = 1 ; i <= 3 ; i = i + 1){
        ok = ok && q.dequeue(t) && t->getRequestID() == i;
        delete t;
    }
    check(ok , "T3 FIFO order 1 , 2 , 3");
}

void testUR(){
    UR_PriQueue q;
    q.enqueue(mk(7 , 3 , 5));
    q.enqueue(mk(2 , 4 , 9));
    q.enqueue(mk(8 , 2 , 9));
    q.enqueue(mk(3 , 2 , 9));
    int expected[4] = {3 , 8 , 2 , 7};
    Ticket* t = nullptr;
    bool ok = true;
    for (int i = 0 ; i < 4 ; i = i + 1){
        ok = ok && q.dequeue(t) && t->getRequestID() == expected[i];
        delete t;
    }
    check(ok , "T4 UR order 3 , 8 , 2 , 7");
}

void testCancel(){
    NR_Queue q;
    for (int i = 1 ; i <= 4 ; i = i + 1){
        q.enqueue(mk(i , i));
    }
    Ticket* t = nullptr;
    check(q.removeByRID(3 , t) && t->getRequestID() == 3 , "T5 remove middle");
    delete t;
    check(q.removeByRID(1 , t) && t->getRequestID() == 1 , "T5 remove first");
    delete t;
    check(q.removeByRID(4 , t) && t->getRequestID() == 4 , "T5 remove last");
    delete t;
    check(!q.removeByRID(99 , t) , "T5 missing RID returns false");
    check(q.getCount() == 1 , "T5 count == 1");
    q.enqueue(mk(5 , 5));
    check(q.getCount() == 2 , "T5 enqueue after removing last");
    bool ok = q.dequeue(t) && t->getRequestID() == 2;
    delete t;
    ok = ok && q.dequeue(t) && t->getRequestID() == 5;
    delete t;
    check(ok , "T5 remaining order 2 , 5");
}
void testCompleted(){
    Completed_PriQueue q;
    int rids[] = {5 , 2 , 9 , 1 , 4};
    int fts[] = {10 , 7 , 7 , 12 , 7};
    for (int i = 0 ; i < 5 ; i = i + 1){
        Ticket* t = mk(rids[i] , 1);
        t->setFinishTime(fts[i]);
        q.enqueue(t);
    }
    int expected[5] = {2 , 4 , 9 , 5 , 1};
    Ticket* t = nullptr;
    bool ok = true;
    for (int i = 0 ; i < 5 ; i = i + 1){
        ok = ok && q.dequeue(t) && t->getRequestID() == expected[i];
        delete t;
    }
    check(ok , "T9 Completed order 2 , 4 , 9 , 5 , 1");
}

void testPointerIdentity(){
    Ticket* original = mk(1 , 1 , 5);
    NR_Queue nr;
    Completed_PriQueue done;
    Ticket* t = nullptr;

    nr.enqueue(original);
    nr.dequeue(t);
    check(t == original , "T10 NR dequeue same pointer");

    done.enqueue(t);
    done.dequeue(t);
    check(t == original , "T10 Completed same pointer");

    nr.enqueue(t);
    Ticket* removed = nullptr;
    nr.removeByRID(1 , removed);
    check(removed == original , "T10 removeByRID same pointer");
    delete original;
}

void testQueueEdgeCases(){
    Queue<Ticket*> q;
    Ticket* a = mk(10,1);
    Ticket* b = mk(20,2);
    Ticket* out = nullptr;
    
    check(!q.getEntry(1,out) && !q.getEntry(0,out), "Q_Edge getEntry on empty");
    q.enqueue(a);
    check(q.dequeue(out) && out == a && q.isEmpty(), "Q_Edge dequeue single item");
    
    q.enqueue(b);
    check(q.getCount() == 1 && q.peek(out) && out == b, "Q_Edge enqueue after empty");
    
    delete a;
    delete b;
}

void testRemoveSingleNR(){
    NR_Queue q;
    Ticket* a = mk(50,1);
    Ticket* b = mk(60,2);
    Ticket* out = nullptr;
    
    q.enqueue(a);
    check(q.removeByRID(50,out) && out == a && q.isEmpty() && q.getCount() == 0, "NR_Single remove only item");
    q.enqueue(b);
    check(q.getCount() == 1 && q.peek(out) && out == b, "NR_Single enqueue after removing only item");
    
    delete a;
    delete b;
}

int main(){
    testEmpty();
    testOne();
    testFIFO();
    testUR();
    testCancel();
    testCompleted();
    testPointerIdentity();
    testQueueEdgeCases();
    testRemoveSingleNR();
    return 0;
}