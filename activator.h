#ifndef ACTIVATOR_H
#define ACTIVATOR_H

void termination_handler(int signum);
void setupMessageQueue();
void sendSplitCommand(int atomic_number);
int chooseRandomAtom();

#endif