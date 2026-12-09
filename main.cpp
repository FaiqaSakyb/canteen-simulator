#include <iostream>
#include <cstdlib>
#include <ctime>
#include "structures.h"
#include "simulation.h"
#include "input.h"
#include "report.h"
using namespace std;

int main() {
    srand((unsigned)time(0));        // different crowd every run

    printWelcome();
    int numCounters = askNumberOfCounters();
    int n = askNumberOfCustomers();

    Customer customers[MAX_CUSTOMERS];
    Counter counters[MAX_COUNTERS];

    generateCustomers(customers, n);
    initCounters(counters, numCounters);
    runSimulation(customers, n, counters, numCounters);

    printReport(customers, n, counters, numCounters);
    compareCounters(customers, n);
    saveResults(customers, n, counters, numCounters);

    return 0;
}
