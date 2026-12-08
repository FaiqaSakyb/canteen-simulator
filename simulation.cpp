// The core of the program: students join one line and each one is
// served by whichever counter becomes free first.
#include "simulation.h"

void initCounters(Counter *counters, int numCounters) {
    for (int i = 0; i < numCounters; i++) {
        (counters + i)->id = i + 1;
        (counters + i)->busyUntil = 0;
        (counters + i)->served = 0;
        (counters + i)->busyMinutes = 0;
    }
}
int findEarliestCounter(Counter *counters, int numCounters) {
    int best = 0;
    for (int i = 1; i < numCounters; i++) {
        if ((counters + i)->busyUntil < (counters + best)->busyUntil) {
            best = i;
        }
    }
    return best;
}
void runSimulation(Customer *customers, int n, Counter *counters, int numCounters) {
    for (int i = 0; i < n; i++) {
        Customer *c = customers + i;                       // pointer to this customer
        int index = findEarliestCounter(counters, numCounters);
        Counter *k = counters + index;                     // pointer to the chosen counter

        // Service starts when BOTH the customer and the counter are ready.
        if (c->arrivalTime > k->busyUntil) {
            c->startTime = c->arrivalTime;
        } else {
            c->startTime = k->busyUntil;
        }
        c->waitTime = c->startTime - c->arrivalTime;

        k->busyUntil = c->startTime + c->prepTime;
        k->served++;
        k->busyMinutes += c->prepTime;
    }
}