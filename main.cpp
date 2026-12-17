#include <cstdlib>
#include "Organizer.h"

int main(){
    srand(time(0));      // seed the random numbers once
    Organizer org;
    org.simulatePhase1();
    return 0;
}