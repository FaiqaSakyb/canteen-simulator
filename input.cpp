#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdlib>
#include "input.h"
using namespace std;

// Keeps asking until the user types a whole number between low and high.
static int askInRange(const char *question, int low, int high) {
    int value;
    while (true) {
        cout << question << " (" << low << "-" << high << "): ";
        if (cin >> value && value >= low && value <= high) {
            return value;
        }
        if (cin.eof()) {
            exit(1);                 // input ended, stop instead of looping forever
        }
        cout << "Invalid input. Please try again.\n";
        cin.clear();                 
        cin.ignore(1000, '\n');      
    }
}

int askNumberOfCounters() {
    return askInRange("How many serving counters are open?", 1, MAX_COUNTERS);
}

int askNumberOfCustomers() {
    return askInRange("How many students arrive during the 60-minute break?", 1, MAX_CUSTOMERS);
}

// Fills the array with random students, then sorts them by arrival time.
void generateCustomers(Customer *customers, int n) {
    for (int i = 0; i < n; i++) {
        (customers + i)->arrivalTime = rand() % 60;       // minute 0 to 59
        (customers + i)->prepTime = 1 + rand() % 5;       // order takes 1 to 5 minutes
        (customers + i)->startTime = 0;
        (customers + i)->waitTime = 0;
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if ((customers + j)->arrivalTime > (customers + j + 1)->arrivalTime) {
                Customer temp = *(customers + j);
                *(customers + j) = *(customers + j + 1);
                *(customers + j + 1) = temp;
            }
        }
    }

    // Number the students in the order they arrive.
    for (int i = 0; i < n; i++) {
        (customers + i)->id = i + 1;
    }
}

void saveResults(Customer *customers, int n, Counter *counters, int numCounters) {
    ofstream file("results.txt");
    if (!file) {
        cout << "Could not create results.txt\n";
        return;
    }

    int total = 0;
    int longest = 0;
    for (int i = 0; i < n; i++) {
        total += (customers + i)->waitTime;
        if ((customers + i)->waitTime > longest) {
            longest = (customers + i)->waitTime;
        }
    }

    file << "CANTEEN RUSH-HOUR SIMULATION RESULTS\n";
    file << "Counters open: " << numCounters << "\n";
    file << "Students: " << n << "\n";
    file << fixed << setprecision(2);
    file << "Average wait: " << (double)total / n << " minutes\n";
    file << "Longest wait: " << longest << " minutes\n\n";

    file << "Student  Arrived  Started  Waited\n";
    for (int i = 0; i < n; i++) {
        file << setw(7) << (customers + i)->id
             << setw(9) << (customers + i)->arrivalTime
             << setw(9) << (customers + i)->startTime
             << setw(8) << (customers + i)->waitTime << "\n";
    }

    file << "\nCounter  Served\n";
    for (int i = 0; i < numCounters; i++) {
        file << setw(7) << (counters + i)->id << setw(8) << (counters + i)->served << "\n";
    }

    file.close();
    cout << "Results saved to results.txt\n";
}
