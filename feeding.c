#include "common.h"
#include "feeding.h"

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

void createNewAtoms(int count, int shm_id) {
    for (int i = 0; i < count; ++i) {
        pid_t pid = fork();
        if (pid == 0) { 
            char shm_id_str[10];
            sprintf(shm_id_str, "%d", shm_id);
            execlp("./atom", "atom", shm_id_str, NULL);
            exit(EXIT_FAILURE);
        } else if (pid < 0) {
            perror("Failed to fork new atom process");
            exit(EXIT_FAILURE);
        }
        
    }
}

void notifyMasterAboutNewAtoms(int count) {
    MasterMessage msg;
    msg.msg_type = 1; 
    msg.new_atoms = count;

    if (msgsnd(msg_queue_id, &msg, sizeof(msg) - sizeof(long), 0) < 0) {
        perror("msgsnd");
        exit(EXIT_FAILURE);
    } else{
        printf("Feeding process: Notified master about %d new atoms\n", count);
    }
}

int main(int argc, char *argv[]) {

    signal(SIGTERM, termination_handler);
    
    setupMessageQueue();

    
    if (argc < 2) {
        fprintf(stderr, "Usage: feeding <shm_id>\n");
        exit(EXIT_FAILURE);
    }
    int shm_id = atoi(argv[1]); // Convert the passed shm_id string to an integer

   
    while (1) {
        createNewAtoms(N_NEW_ATOMS, shm_id); // Create N_NEW_ATOMS new atoms, passing the shared memory ID
        notifyMasterAboutNewAtoms(N_NEW_ATOMS);

        usleep(FEEDING_STEP); // Wait before creating the next batch of atoms
    }

    return 0;
}
