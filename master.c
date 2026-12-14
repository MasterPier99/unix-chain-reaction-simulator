// master.c
#include "common.h"

#define SIM_DURATION 60 
#define ENERGY_EXPLODE_THRESHOLD 10000 



pid_t atom_pids[MAX_ATOMS_N];
pid_t activator_pid;  
pid_t feeding_pid;    
int total_atoms = 0; 
int shm_id;          
int sem_id;          
SimulationStats *stats; 


void initializeSharedResources() {
    
    shm_id = shmget(IPC_PRIVATE, sizeof(SimulationStats), IPC_CREAT | 0666);
    if (shm_id < 0) {
        perror("shmget");
        exit(EXIT_FAILURE);
    }

    stats = (SimulationStats *)shmat(shm_id, NULL, 0);
    if (stats == (SimulationStats *)(-1)) {
        perror("shmat");
        exit(EXIT_FAILURE);
    }

    
    stats->total_energy_produced = 0;
    stats->total_energy_consumed = 0;
    stats->total_splits = 0;
    stats->total_waste = 0;

 
    sem_id = semget(SEM_KEY, 1, IPC_CREAT | 0666);
    if (sem_id < 0) {
        perror("semget");
        exit(EXIT_FAILURE);
    }
    semctl(sem_id, 0, SETVAL, 1);
}


void lockSemaphore() {
    struct sembuf sb = {0, -1, 0};
    semop(sem_id, &sb, 1);
}


void unlockSemaphore() {
    struct sembuf sb = {0, 1, 0};
    semop(sem_id, &sb, 1);
}


void printSimulationStats() {
    lockSemaphore();
    printf("+---------------------------------------+\n");
    printf("| Simulation Statistics                 |\n");
    printf("+----------------------+----------------+\n");
    printf("| Total Energy Produced| %14d |\n", stats->total_energy_produced);
    printf("| Total Energy Consumed| %14d |\n", stats->total_energy_consumed);
    printf("| Total Splits         | %14d |\n", stats->total_splits);
    printf("| Total Waste          | %14d |\n", stats->total_waste);
    printf("+----------------------+----------------+\n");
    unlockSemaphore();
}



void createAtomProcesses(int n) {
    for (int i = 0; i < n; ++i) {
        pid_t pid = fork();
        if (pid == 0) { 
            char shm_id_str[10];
            sprintf(shm_id_str, "%d", shm_id);  
            execlp("./atom", "atom", shm_id_str, NULL);
            exit(EXIT_FAILURE);
        } else if (pid > 0) {
            lockSemaphore();
            atom_pids[total_atoms++] = pid; 
            unlockSemaphore();
        } else {
            perror("Failed to fork atom process");
            exit(EXIT_FAILURE);
        }
    }
}


void createActivatorProcess() {
    activator_pid = fork();
    if (activator_pid == 0) {
        execlp("./activator", "activator", NULL);
        exit(EXIT_FAILURE);
    } else if (activator_pid < 0) {
        perror("Failed to fork activator process");
        exit(EXIT_FAILURE);
    }
}


void createFeedingProcess() {
    feeding_pid = fork();
    if (feeding_pid == 0) {
        char shm_id_str[10];
        sprintf(shm_id_str, "%d", shm_id);
        execlp("./feeding", "feeding", shm_id_str, NULL);
        exit(EXIT_FAILURE);
    } else if (feeding_pid < 0) {
        perror("Failed to fork feeding process");
        exit(EXIT_FAILURE);
    }
}


void manageSimulation() {
    int elapsed_seconds = 0;
    while (1) {
        lockSemaphore();

        
        int energy_to_consume = stats->total_energy_produced / 5;
        stats->total_energy_consumed += energy_to_consume;

        
        if (stats->total_energy_consumed > stats->total_energy_produced) {
            printf("Simulation ending: Blackout condition met.\n");
            unlockSemaphore();
            break;
        }

        
        if (stats->total_energy_produced - stats->total_energy_consumed > ENERGY_EXPLODE_THRESHOLD) {
            printf("Simulation ending: Explode condition met.\n");
            unlockSemaphore();
            break;
        }

        unlockSemaphore();

        printSimulationStats();

        
        if (++elapsed_seconds >= SIM_DURATION) {
            printf("Simulation ending: Timeout reached.\n");
            break;
        }

        sleep(1); 
    }

    
    for (int i = 0; i < total_atoms; ++i) {
        kill(atom_pids[i], SIGTERM);
    }
    kill(activator_pid, SIGTERM);
    kill(feeding_pid, SIGTERM);

    
}


int main() {
  
    initializeSharedResources();

   
    createAtomProcesses(N_INIT_ATOM);
    createActivatorProcess();
    createFeedingProcess();

   
    manageSimulation();

    return 0;
}

