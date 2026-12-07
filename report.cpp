#include <iostream>
#include <iomanip>
#include "report.h"
#include "simulation.h"
using namespace std;

void printWelcome() {
    cout << "==============================================\n";
    cout << "     CANTEEN RUSH-HOUR SIMULATOR\n";
    cout << "  How many counters does break time need?\n";
    cout << "==============================================\n\n";
}

double averageWait(Customer *customers, int n) {
    int total = 0;
    for (int i = 0; i < n; i++) {
        total += (customers + i)->waitTime;
    }
    return (double)total / n;
}

// The most students standing in line at the same moment.
int longestQueue(Customer *customers, int n) {
    int lastStart = 0;
    for (int i = 0; i < n; i++) {
        if ((customers + i)->startTime > lastStart) {
            lastStart = (customers + i)->startTime;
        }
    }

    int biggest = 0;
    for (int minute = 0; minute <= lastStart; minute++) {
        int waiting = 0;
        for (int i = 0; i < n; i++) {
            // in line = already arrived but service has not started yet
            if ((customers + i)->arrivalTime <= minute && (customers + i)->startTime > minute) {
                waiting++;
            }
        }
        if (waiting > biggest) {
            biggest = waiting;
        }
    }
    return biggest;
}

void printReport(Customer *customers, int n, Counter *counters, int numCounters) {
    int longest = 0;
    for (int i = 0; i < n; i++) {
        if ((customers + i)->waitTime > longest) {
            longest = (customers + i)->waitTime;
        }
    }

    // Time the canteen finished serving everyone (used for % busy).
    int finishTime = 0;
    for (int i = 0; i < numCounters; i++) {
        if ((counters + i)->busyUntil > finishTime) {
            finishTime = (counters + i)->busyUntil;
        }
    }

    cout << "\n---------------- RESULTS ----------------\n";
    cout << "Students served    : " << n << "\n";
    cout << "Counters open      : " << numCounters << "\n";
    cout << fixed << setprecision(2);
    cout << "Average wait       : " << averageWait(customers, n) << " minutes\n";
    cout << "Longest wait       : " << longest << " minutes\n";
    cout << "Longest line       : " << longestQueue(customers, n) << " students\n";
    cout << "Everyone served by : minute " << finishTime << "\n\n";

    cout << "Counter   Served   Busy (min)   Busy %\n";
    cout << "-----------------------------------------\n";
    for (int i = 0; i < numCounters; i++) {
        double percent = 0;
        if (finishTime > 0) {
            percent = 100.0 * (counters + i)->busyMinutes / finishTime;
        }
        cout << setw(7) << (counters + i)->id
             << setw(9) << (counters + i)->served
             << setw(13) << (counters + i)->busyMinutes
             << setw(9) << setprecision(1) << percent << "%\n";
    }
}

// BONUS: tries 1 to MAX_COUNTERS counters on the SAME students and recommends
// the smallest number that keeps the average wait under the target.
void compareCounters(Customer *customers, int n) {
    const double TARGET = 5.0;

    Customer *copy = new Customer[n];          // dynamic array, so the original stays safe
    for (int i = 0; i < n; i++) {
        *(copy + i) = *(customers + i);
    }

    cout << "\n------- COMPARING NUMBER OF COUNTERS -------\n";
    cout << "Counters   Average wait   Longest wait\n";
    cout << "----------------------------------------\n";

    int recommended = 0;
    for (int c = 1; c <= MAX_COUNTERS; c++) {
        Counter trial[MAX_COUNTERS];
        initCounters(trial, c);
        runSimulation(copy, n, trial, c);

        int longest = 0;
        for (int i = 0; i < n; i++) {
            if ((copy + i)->waitTime > longest) {
                longest = (copy + i)->waitTime;
            }
        }

        double avg = averageWait(copy, n);
        cout << setw(8) << c << setw(12) << fixed << setprecision(2) << avg
             << " min" << setw(10) << longest << " min\n";

        if (recommended == 0 && avg <= TARGET) {
            recommended = c;
        }
    }

    if (recommended > 0) {
        cout << "\nRecommendation: open " << recommended
             << " counter(s) to keep the average wait under "
             << (int)TARGET << " minutes.\n";
    } else {
        cout << "\nEven " << MAX_COUNTERS << " counters cannot keep the average wait under "
             << (int)TARGET << " minutes for this crowd.\n";
    }

    delete[] copy;
}
