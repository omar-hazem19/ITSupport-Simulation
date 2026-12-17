#ifndef LOCATION_H
#define LOCATION_H
#include <string>
using namespace std;

class Location{
private:
    int LID;
    string name;
    int ticketCount;

    public:
    Location(){
        LID =0;
        name = "";
        ticketCount=0;
    }

    Location(int id, string n){
        LID =id;
        name=n;
        ticketCount=0;
    }

    int getLID(){
        return LID;
    }
    void setLID(int id){
        LID = id;
    }

    string getName(){
        return name;
    }
    void setName(string n){
        name = n;
    }

    int getTicketCount(){
        return ticketCount;
    }
    void addTicket(){
        ticketCount++;
    }
};
#endif