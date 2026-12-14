#ifndef ATOM_H
#define ATOM_H

void termination_handler(int signum);
void setupMessageQueue();
void setupSemaphore();
void lockSemaphore();
void unlockSemaphore();
static inline int max(int a, int b);
void handleSplitCommand(int atomic_number, int shm_id);
void checkForSplitCommand(int atomic_number, int shm_id);

#endif