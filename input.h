#ifndef INPUT_H
#define INPUT_H

#include "structures.h"

int askNumberOfCounters();
int askNumberOfCustomers();
void generateCustomers(Customer *customers, int n);
void saveResults(Customer *customers, int n, Counter *counters, int numCounters);

#endif