<h1 align="center">⚛️ UNIX Chain Reaction Simulator</h1>

<p align="center">
  <img src="https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white" />
  <img src="https://img.shields.io/badge/UNIX-System_V_IPC-0d1117?style=for-the-badge&logo=linux&logoColor=white" />
  <img src="https://img.shields.io/badge/University_of_Turin-Operating_Systems-1f6feb?style=for-the-badge" />
</p>

<p align="center">
  A multi-process simulation of a nuclear chain reaction, written in C for the <b>Operating Systems</b> course
  (BSc Computer Science, University of Turin). Atoms, the activator and the feeder are separate UNIX processes
  that cooperate through <b>shared memory</b>, <b>semaphores</b>, <b>message queues</b> and <b>signals</b>.
</p>

---

## 🧩 Architecture

```text
                 ┌───────────────────────────────┐
                 │            master             │
                 │ creates IPC, spawns processes,│
                 │ consumes energy, checks end   │
                 └──────┬───────────┬────────────┘
             fork/exec  │           │  fork/exec
        ┌───────────────┘           └───────────────┐
        ▼                                           ▼
 ┌─────────────┐   split command    ┌──────────────────────┐
 │  activator  │ ── message queue ─▶│   atom  (× N procs)  │
 └─────────────┘                    │ splits via fork(),   │
 ┌─────────────┐   fork/exec atoms  │ writes energy stats  │
 │   feeding   │ ──────────────────▶│                      │
 └─────────────┘                    └──────────┬───────────┘
                                               │ semaphore-protected
                                               ▼
                                  ┌──────────────────────────┐
                                  │ shared memory: stats     │
                                  │ energy produced/consumed │
                                  │ splits, waste            │
                                  └──────────────────────────┘
```

| Process | Role |
|---|---|
| `master` | Creates the shared memory segment and the semaphore, spawns the initial atoms, the activator and the feeder. Every second it consumes part of the produced energy, prints the statistics and checks the end conditions. |
| `atom` | Gets a random atomic number and listens on the message queue. On a split command it `fork()`s: the energy released is added to the shared statistics. Atoms below the minimum atomic number become waste. |
| `activator` | Periodically picks an atomic number and sends a split command through the message queue. |
| `feeding` | Periodically injects new atom processes into the simulation. |

### End conditions
- **Blackout:** consumed energy exceeds produced energy
- **Explode:** available energy goes over the threshold
- **Timeout:** the simulation reaches its maximum duration

## 🛠️ OS concepts used

`fork()` · `execlp()` · `shmget/shmat` · `semget/semop` · `msgget/msgsnd/msgrcv` · `signal()` / `SIGTERM` · process synchronisation and mutual exclusion

## ▶️ Build & run

Requires a UNIX-like system (Linux or macOS) and `gcc`.

```bash
make        # builds master, atom, activator, feeding
./master    # starts the simulation
make clean
```

Parameters (number of atoms, step intervals, thresholds, duration) are defined in [`common.h`](common.h) and [`master.c`](master.c).

---

<p align="center">Made by <a href="https://github.com/MasterPier99">Piergiorgio Rodilosso</a></p>
