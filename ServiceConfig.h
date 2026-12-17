#ifndef SERVICECONFIG_H
#define SERVICECONFIG_H
#include "Queue.h"

class ServiceConfig{
    private:
    char category;
    int duration;
    public:
    ServiceConfig(){}
    

    ServiceConfig(char c, int d) {
        category = c;
        duration = d;
    }
    

    char getCategory() const {
        return category;
    }
    
    int getDuration() const {
        return duration;
    }
};

class Config_Queue : public Queue<ServiceConfig*>{
    public:
    // FIX: Implemented missing methods to prevent future linker errors
    void addConfig(ServiceConfig* config) {
        enqueue(config);
    }
    
    bool getConfig(int problemCode, ServiceConfig*& config) const {
        // Assuming problemCode matches the 1-based queue position
        return getEntry(problemCode, config);
    }
};
#endif