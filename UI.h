#ifndef UI_H
#define UI_H
#include <cctype>
#include <iostream>
#include <string>
#include "Queue.h"
#include "Ticket.h"
#include "Technician.h"
using namespace std;

// UI (owner: M1)
// Console input/output ONLY. The UI never opens, reads or writes any file.
class UI{
private:
    string trim(const string& s){
        size_t start = 0;
        while (start < s.length() && isspace(static_cast<unsigned char>(s[start]))){
            start++;
        }
        size_t end = s.length();
        while (end > start && isspace(static_cast<unsigned char>(s[end - 1]))){
            end--;
        }
        return s.substr(start, end - start);
    }

    // Prints "label: count [id id id]"  e.g.  "Waiting NR: 3 [8 10 13]"
    void showTickets(string label, const Queue<Ticket*>& list){
        cout << label << ": " << list.getCount() << " [";
        Ticket* t = nullptr;
        for (int i = 1; i <= list.getCount(); i++){
            if (list.getEntry(i, t) && t != nullptr){
                cout << t->getRequestID();
            }
            else{
                cout << "none";
            }
            if (i < list.getCount()){
                cout << " ";
            }
        }
        cout << "]" << endl;
    }

    // Prints free technicians  e.g.  "Free GT: 2 [4 5]"
    void showTechs(string label, const Queue<Technician*>& list){
        cout << label << ": " << list.getCount() << " [";
        Technician* tech = nullptr;
        for (int i = 1; i <= list.getCount(); i++){
            if (list.getEntry(i, tech) && tech != nullptr){
                cout << tech->getTID();
            }
            else{
                cout << "none";
            }
            if (i < list.getCount()){
                cout << " ";
            }
        }
        cout << "]" << endl;
    }

    // Prints busy technicians with their tickets  e.g.  "In service: 2 [T1(R3) T4(R5)]"
    void showBusy(const Queue<Technician*>& busy){
        cout << "In service: " << busy.getCount() << " [";
        Technician* tech = nullptr;
        for (int i = 1; i <= busy.getCount(); i++){
            if (busy.getEntry(i, tech) && tech != nullptr){
                cout << "T" << tech->getTID() << "(";
                if (tech->getCurrentTicket() != nullptr){
                    cout << "R" << tech->getCurrentTicket()->getRequestID();
                }
                cout << ")";
            }
            else{
                cout << "none";
            }
            if (i < busy.getCount()){
                cout << " ";
            }
        }
        cout << "]" << endl;
    }

    // Phase 1 style line  e.g.  "Waiting NR : 4"  or  "Waiting NR : none"
    void showListPhase1(string label, const Queue<Ticket*>& list){
        cout << label << ": ";
        if (list.isEmpty()){
            cout << "none" << endl;
            return;
        }
        Ticket* t = nullptr;
        for (int i = 1; i <= list.getCount(); i++){
            if (list.getEntry(i, t) && t != nullptr){
                cout << t->getRequestID();
            }
            else{
                cout << "none";
            }
            if (i < list.getCount()){
                cout << " ";
            }
        }
        cout << endl;
    }

public:
    // ---------- start of the program ----------
    void printTitle(){
        cout << "University IT Support Management System" << endl;
    }

    // Returns 'I' (Interactive) or 'S' (Silent). Keeps asking until the answer is valid.
    char readMode(){
        string line;
        while (true){
            cout << "Choose mode [I=Interactive, S=Silent]: ";
            if (!getline(cin, line)){
                return 'S';               // input closed: do not loop forever
            }
            string cleaned = trim(line);
            if (cleaned.length() == 1){
                char mode = cleaned[0];
                if (mode == 'I' || mode == 'i'){
                    return 'I';
                }
                if (mode == 'S' || mode == 's'){
                    return 'S';
                }
            }
        }
    }

    // Only READS the name from the keyboard; the Organizer opens the file.
    string readFileName(){
        string name;
        cout << "Input file: ";
        if (!getline(cin, name)){
            return "";
        }
        return trim(name);
    }

    // Only READS the name from the keyboard; the Organizer writes the file.
    string readOutputFileName(){
        string name;
        cout << "Output file: ";
        if (!getline(cin, name)){
            return "";
        }
        return trim(name);
    }

    // ---------- Phase 2 screen (Interactive mode, end of every minute) ----------
    void printMinute(int minute,
                     const Queue<Ticket*>& waitingUR, const Queue<Ticket*>& waitingSR,
                     const Queue<Ticket*>& waitingNR,
                     const Queue<Technician*>& freeST, const Queue<Technician*>& freeGT,
                     const Queue<Technician*>& busy,
                     const Queue<Ticket*>& completed, const Queue<Ticket*>& cancelled,
                     int ignoredCancellations){
        cout << "Minute: " << minute << endl;
        showTickets("Waiting UR", waitingUR);
        showTickets("Waiting SR", waitingSR);
        showTickets("Waiting NR", waitingNR);
        showTechs("Free ST", freeST);
        showTechs("Free GT", freeGT);
        showBusy(busy);
        showTickets("Completed", completed);
        showTickets("Accepted cancellations", cancelled);
        cout << "Ignored cancellations: " << ignoredCancellations << endl;
        cout << "----------------------------------------" << endl;
    }

    // ---------- Phase 1 screen (kept so the Phase 1.2 Organizer still compiles) ----------
    void printState(int minute, const Queue<Ticket*>& waitingUR, const Queue<Ticket*>& waitingSR,
                    const Queue<Ticket*>& waitingNR, const Queue<Ticket*>& completed,
                    const Queue<Ticket*>& cancelled){
        cout << "Minute: " << minute << endl;
        showListPhase1("Waiting UR ", waitingUR);
        showListPhase1("Waiting SR ", waitingSR);
        showListPhase1("Waiting NR ", waitingNR);
        showListPhase1("Completed ", completed);
        showTickets("Accepted cancellations", cancelled);
    }

    void waitForEnter(){
        string line;
        cout << "Press enter to move on to the next minute." << endl;
        getline(cin, line);
    }

    // ---------- Silent mode messages ----------
    void printSilentStart(){
        cout << "Silent Mode" << endl;
        cout << "Simulation Starts..." << endl;
    }

    // Printed at the end in BOTH modes
    void printSimulationEnd(){
        cout << "Simulation ends, Output file created" << endl;
    }

    void printMessage(string msg){
        cout << msg << endl;
    }
};

#endif