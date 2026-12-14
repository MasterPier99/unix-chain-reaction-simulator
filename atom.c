// atom.c
#include "common.h"
#include <sys/wait.h>

int msg_queue_id;
int sem_id;      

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


void setupSemaphore() {
    sem_id = semget(SEM_KEY, 1, 0666 | IPC_CREAT);
    if (sem_id < 0) {
        perror("semget");
        exit(EXIT_FAILURE);
    }
}


void lockSemaphore() {
    struct sembuf sb = {0, -1, 0};
    semop(sem_id, &sb, 1);
}


void unlockSemaphore() {
    struct sembuf sb = {0, 1, 0};
    semop(sem_id, &sb, 1);
}

static inline int max(int a, int b) {
    return (a > b) ? a : b;
}


void handleSplitCommand(int atomic_number, int shm_id) {
    printf("Atom process (pid: %d): Handling split command for atomic number %d\n", getpid(), atomic_number);
    
   
    if (atomic_number > MIN_ATOMIC_NUMBER) {
        int parent_atomic_number, child_atomic_number;
        child_atomic_number = rand() % (atomic_number - 1) + 1;
        pid_t pid = fork();
        
        if (pid == 0) { 

            
            
            printf("Child atom (pid: %d): Atomic number %d\n", getpid(), child_atomic_number);
            
           
            exit(0);
        } else if (pid > 0) { 
            parent_atomic_number = atomic_number - child_atomic_number;
            
            
            wait(NULL);
            
           
            lockSemaphore();
            SimulationStats *stats = (SimulationStats *)shmat(shm_id, NULL, 0);
            if (stats != (SimulationStats *)(-1)) {
                int energy_released = parent_atomic_number * child_atomic_number - max(parent_atomic_number, child_atomic_number);
                stats->total_energy_produced += energy_released;
                stats->total_splits++;
                
                printf("Atom process (pid: %d): Energy produced %d, Total splits %d\n", getpid(), energy_released, stats->total_splits);
                shmdt(stats);
            } else {
                printf("Atom process (pid: %d): Failed to attach shared memory\n", getpid());
            }
            unlockSemaphore();
        } else {
            perror("Failed to fork for atom splitting");
            exit(EXIT_FAILURE);
        }
    } else {
        lockSemaphore();
        SimulationStats *stats = (SimulationStats *)shmat(shm_id, NULL, 0);
        if (stats != (SimulationStats *)(-1)) {
            stats->total_waste++;
            shmdt(stats);
        }
        unlockSemaphore();
        exit(0);
    }
}



void checkForSplitCommand(int atomic_number, int shm_id) {
    AtomMessage msg;
    if (msgrcv(msg_queue_id, &msg, sizeof(msg) - sizeof(long), atomic_number, IPC_NOWAIT) >= 0) {
        if (msg.command == 1) {
            handleSplitCommand(atomic_number, shm_id);
        }
    }
}

int main(int argc, char *argv[]) {
    
    signal(SIGTERM, termination_handler);

        if (argc < 2) {
        fprintf(stderr, "Usage: %s <shm_id>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int shm_id = atoi(argv[1]); 

    srand(time(NULL) ^ getpid());
    int atomic_number = rand() % MAX_ATOMS_N + 1;


    setupMessageQueue();
    setupSemaphore();



    while (1) {
        checkForSplitCommand(atomic_number, shm_id);
        sleep(1);  
    }

    return 0;
}

