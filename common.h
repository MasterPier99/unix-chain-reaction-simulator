// Common.h
#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/msg.h>
#include <time.h>
#include <signal.h>

// Constants
#define MAX_ATOMS_N 100
#define MIN_ATOMIC_NUMBER 25
#define N_INIT_ATOM 10
#define N_NEW_ATOMS 5
#define ENERGY_DEMAND 10
#define FEEDING_STEP 1000000  // in microseconds
#define ACTIVATOR_STEP 1      // in seconds
#define MSG_QUEUE_KEY 1234
#define SEM_KEY 5678

// Structure for simulation statistics
typedef struct {
    int total_energy_produced;
    int total_energy_consumed;
    int total_splits;
    int total_waste;
    int total_atoms;
} SimulationStats;

// Structure for atom messages
typedef struct {
    long msg_type;  // Message type
    int command;    // Command for the atom process
} AtomMessage;

#endif