#ifndef TICKET_H
#define TICKET_H
#include <string>
using namespace std;

class Ticket{
private:
string type;
int RID;
int QT;
int LID;
int PC;
int PR;
int AT;
int ST;
int FT;
int TID;
string status;

public:
    Ticket(string t, int qt, int rid, int lid, int pc, int pr){
        type=t;
        QT=qt;
        RID= rid;
        LID = lid;
        PC = pc;
        PR =pr;
        AT=0;
        ST = 0;
        FT = 0;
        TID =0;
        status = "Waiting";
    }

    int getRequestID(){
        return RID;
    }

    int getQueueTime(){
        return QT;
    }

    int getPriority(){
        return PR;
    }

    int getFinishTime(){
        return FT;
    }
    
    void setFinishTime(int f){
        FT = f;
    }
    
    string getType(){
        return type;
    }
    
    int getLocationID(){
        return LID;
    }
    
    int getProblemCode(){
        return PC;
    }
    
    string getStatus(){
        return status;
    }
    
    void setStatus(string s){
        status=s;
    }
    
    void setTechID(int t){
        TID = t;
    }
    
    int getTechID(){
        return TID;
    }
};


#endif