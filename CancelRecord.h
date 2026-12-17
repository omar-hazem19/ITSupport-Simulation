#ifndef CANCELRECORD_H
#define CANCELRECORD_H
using namespace std;

class CancelRecord{
private:
    int CT;
    int RID;

    public:
    CancelRecord(){
        CT = 0;
        RID=0;
    }

    CancelRecord(int ct, int rid){
        CT =ct;
        RID=rid;
    }

    int getCT(){
        return CT;
    }
    int getRID(){
        return RID;
    }
};
#endif