# Parking Lot Simulation (Concurrency in C)

##  Overview

This lab simulates a **parking lot system** using **multithreading in C**.  
Multiple cars (threads) arrive, wait for available parking spots, park for a while, and then leave.

The system demonstrates key concurrency concepts such as:
- Semaphores
- Mutex locks
- Thread synchronization
- Shared resource management

---

##  Core Concepts

###  Semaphore (Parking Spots)
A semaphore is used to control how many cars can park at the same time.

- Initialized with the number of parking spots
- Each car must acquire a spot using `sem_wait()`
- If no spots are available → the car waits
- When a car leaves → it releases the spot using `sem_post()`
---

###  Mutex (Data Protection)

A mutex is used to protect shared variables:
- `waiting`
- `parked`
- `completed`
- `total_wait`

---

### Threads (Cars)

Each car is a thread that follows this lifecycle:

1. Arrives
2. Requests a parking spot
3. Waits if necessary
4. Parks for a random time
5. Leaves and frees the spot

---

## Dashboard (ncurses UI)

The dashboard displays the system in real time using `ncurses`.

It shows:
- Waiting cars
- Parked cars
- Completed cars
- Average wait time
- Event logs

---

## Logging System

- Stores the last **20 events**
- Each log includes a **timestamp**
- Uses a **circular buffer**
- Protected by a mutex for thread safety

---

---

## How It Works

1. The system initializes:
   - Semaphore (parking spots)
   - Dashboard (ncurses)

2. Car threads are created with slight delays

3. Each car:
   - Logs arrival
   - Attempts to park (may wait)
   - Logs parking
   - Sleeps (simulates parking)
   - Leaves and logs departure

4. The dashboard continuously:
   - Reads shared data (thread-safe)
   - Displays updated stats and logs

---

## ▶️ Compilation & Execution

```bash
gcc -o parking main.c parking.c car.c dashboard.c -lpthread -lncurses
./parking
