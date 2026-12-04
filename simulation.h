#ifndef SIMULATION_H
#define SIMULATION_H

#include "structures.h"

void initCounters(Counter *counters, int numCounters);
int findEarliestCounter(Counter *counters, int numCounters);
void runSimulation(Customer *customers, int n, Counter *counters, int numCounters);

#endif