#ifndef SERVICECONFIG_H
#define SERVICECONFIG_H
#include "Queue.h"

class ServiceConfig{
private:
    char category;
    int duration;

public:
    ServiceConfig(){
        category = ' ';
        duration = 0;
    }

    ServiceConfig(char c, int d){
        category = c;
        duration = d;
    }

    char getCategory() const{
        return category;
    }

    int getDuration() const{
        return duration;
    }
};

class Config_Queue : public Queue<ServiceConfig*>{
public:
    void addConfig(ServiceConfig* config){
        enqueue(config);
    }

    bool getConfig(int problemCode, ServiceConfig*& config) const{
        if (!getEntry(problemCode, config) || config == nullptr){
            config = nullptr;
            return false;
        }
        return true;
    }
};

#endif