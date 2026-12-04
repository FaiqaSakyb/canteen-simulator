// structures.h  -  shared by everyone (uploaded by the leader)
#ifndef STRUCTURES_H
#define STRUCTURES_H

const int MAX_CUSTOMERS = 200;
const int MAX_COUNTERS = 5;

struct Customer {
    int id;
    int arrivalTime;   // minute the student joins the line
    int prepTime;      // minutes their order takes
    int startTime;     // minute service starts
    int waitTime;      // startTime - arrivalTime
};

struct Counter {
    int id;
    int busyUntil;     // minute the counter becomes free
    int served;        // customers served so far
    int busyMinutes;   // total minutes spent serving
};

#endif
