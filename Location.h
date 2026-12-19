#ifndef LOCATION_H
#define LOCATION_H
#include <string>
using namespace std;

// Location (owner: M1)
// Stored in an indexed array (index = LID). Also keeps the statistics of its tickets.
class Location{
private:
    int LID;
    string name;
    int ticketCount;               // all requests from this location
    int completedCount;            // requests from this location that were completed
    int cancelledCount;            // NR requests from this location that were cancelled
    long long totalWaitingTime;    // sum of WT of completed tickets
    long long totalResolutionTime; // sum of (FT - QT) of completed tickets

public:
    Location(){
        LID = 0;
        name = "";
        ticketCount = 0;
        completedCount = 0;
        cancelledCount = 0;
        totalWaitingTime = 0;
        totalResolutionTime = 0;
    }

    Location(int id, string n){
        LID = id;
        name = n;
        ticketCount = 0;
        completedCount = 0;
        cancelledCount = 0;
        totalWaitingTime = 0;
        totalResolutionTime = 0;
    }

    int getLID() const{
        return LID;
    }
    void setLID(int id){
        LID = id;
    }

    string getName() const{
        return name;
    }
    void setName(string n){
        name = n;
    }

    // ---------- counts ----------
    int getTicketCount() const{
        return ticketCount;
    }
    void addTicket(){
        ticketCount++;
    }

    int getCompletedCount() const{
        return completedCount;
    }
    // call once when a ticket of this location is completed
    void addCompleted(int waitingTime, int resolutionTime){
        completedCount++;
        totalWaitingTime = totalWaitingTime + waitingTime;
        totalResolutionTime = totalResolutionTime + resolutionTime;
    }

    int getCancelledCount() const{
        return cancelledCount;
    }
    // call once when an NR ticket of this location is cancelled
    void addCancelled(){
        cancelledCount++;
    }

    // ---------- averages (0 if nothing completed, to avoid dividing by 0) ----------
    double getAvgWaitingTime() const{
        if (completedCount == 0){
            return 0.0;
        }
        return static_cast<double>(totalWaitingTime) / completedCount;
    }

    double getAvgResolutionTime() const{
        if (completedCount == 0){
            return 0.0;
        }
        return static_cast<double>(totalResolutionTime) / completedCount;
    }
};

#endif