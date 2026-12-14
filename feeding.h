#ifndef FEEDING_H
#define FEEDING_H

typedef struct {
    long msg_type;  
    int new_atoms;  
} MasterMessage;

void termination_handler(int signum);
void setupMessageQueue();
void createNewAtoms(int count, int shm_id);
void notifyMasterAboutNewAtoms(int count);

#endif