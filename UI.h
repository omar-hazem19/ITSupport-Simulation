#ifndef UI_H
#define UI_H
#include <iostream>
#include <string>
#include "Ticket.h"
using namespace std;

class UI{
    private:
    template <typename ListType>
    void showList(string label, ListType& list)
    {
        cout << label << ": ";
        if (list.isEmpty()){
            cout <<"none"<< endl;
            return;
        }

        Ticket* t;
        for (int i=1; i<= list.getCount();i++){
            list.getEntry(i, t);
            cout <<t->getRequestID();
            if (i < list.getCount())
                cout << " ";
        }
        cout << endl;
    }

    template <typename ListType>
    void showCancelled(ListType& list)
    {
        cout << "Accepted cancellations: " << list.getCount() << " [";

        Ticket* t;
        for (int i = 1; i <= list.getCount(); i++)
        {
            list.getEntry(i, t);
            cout << t->getRequestID();
            if (i < list.getCount())
                cout << " ";
        }
        cout <<"]"<< endl;
    }

    public:
    void printTitle(){
        cout <<"University IT Support Management System"<<endl;
    }

    char readMode(){
        string line;
        char mode =' ';

        while (mode !='I'&&mode !='S')
        {
            cout << "Choose mode [I=Interactive, S=Silent]: ";
            getline(cin, line);

            if (line.length()>0)
            {
                mode=line[0];
                if (mode == 'i'){
                    mode = 'I';
                }
                if (mode == 's'){
                mode = 'S';
                }
            }
        }
        return mode;
    }

    string readFileName()
    {
        string name;
        cout <<"Input file: ";
        getline(cin, name);
        return name;
    }

    template <typename URList, typename SRList, typename NRList, typename DoneList, typename CancelList>
    void printState(int minute, URList& waitingUR, SRList& waitingSR,
                    NRList& waitingNR, DoneList& completed,
                    CancelList& cancelled)
    {
        cout << "Minute: " << minute << endl;
        showList("Waiting UR ", waitingUR);
        showList("Waiting SR ", waitingSR);
        showList("Waiting NR ", waitingNR);
        showList("Completed ", completed);
        showCancelled(cancelled);
    }

    void waitForEnter(){
        string line;
        cout << "Press enter to move on to the next minute." << endl;
        getline(cin, line);
    }

    void printSilentStart(){
        cout <<"Silent Mode" << endl;
        cout <<"Simulation Starts..."<< endl;
    }

    void printMessage(string msg){
        cout <<msg <<endl;
    }
};
#endif