#ifndef REPORT_H
#define REPORT_H

#include "structures.h"

void printWelcome();
double averageWait(Customer *customers, int n);
int longestQueue(Customer *customers, int n);
void printReport(Customer *customers, int n, Counter *counters, int numCounters);
void compareCounters(Customer *customers, int n);   // bonus: the original feature

#endif
