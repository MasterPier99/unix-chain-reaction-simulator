#include "common.h"
#include "activator.h"

int msg_queue_id; 

void termination_handler(int signum) {
    (void)signum;
    
    exit(0); 
}

void setupMessageQueue() {
    
    msg_queue_id = msgget(MSG_QUEUE_KEY, 0666 | IPC_CREAT);
    if (msg_queue_id < 0) {
        perror("msgget");
        exit(EXIT_FAILURE);
    }
}

void sendSplitCommand(int atomic_number) {
    AtomMessage msg;
    msg.msg_type = atomic_number;  
    msg.command = 1;              

    
    if (msgsnd(msg_queue_id, &msg, sizeof(msg) - sizeof(long), 0) < 0) {
        perror("msgsnd");
        exit(EXIT_FAILURE);
    }
    else{
        printf("Activator: Sent split command to atom with atomic number %d\n", atomic_number);
    }
}

int chooseRandomAtom() {
    
    return rand() % MAX_ATOMS_N + 1; 
}

int main() {

    signal(SIGTERM, termination_handler);

    setupMessageQueue();

    srand(time(NULL)); 

    
    while (1) {
        int target_atomic_number = chooseRandomAtom();
        sendSplitCommand(target_atomic_number);

        
        sleep(ACTIVATOR_STEP);
    }

    return 0;
}
