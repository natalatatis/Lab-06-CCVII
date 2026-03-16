#include "parking.h"
#include <pthread.h>
#include <time.h>

// Semaphore for parking spots
static sem_t parking_sem;

// Mutex for statistics
static pthread_mutex_t stats_mutex = PTHREAD_MUTEX_INITIALIZER;

// Counters
static int waiting = 0;
static int parked = 0;
static int completed = 0;

static double total_wait = 0.0;

// Intilize the parking system
void parking_init(int spots){
    sem_init(&parking_sem, 0, spots);
}

// Car requests parking
void parking_enter(int car_id, double *wait_time){
    // Record the start time
    time_t start = time(NULL);

    // Increment waiting cars
    pthread_mutex_lock(&stats_mutex);
    waiting++;
    pthread_mutex_unlock(&stats_mutex);

    // Wait for a spot
    sem_wait(&parking_sem);

    // End time
    time_t end = time(NULL);

    // Calculate wait time
    *wait_time = difftime(end, start);

    // Update statistics 
    pthread_mutex_lock(&stats_mutex);
    waiting--;
    parked++;
    total_wait += *wait_time;
    pthread_mutex_unlock(&stats_mutex);
}

// Car leaves the parking
void parking_leave(int car_id){
    pthread_mutex_lock(&stats_mutex);
    parked--;
    completed++;
    pthread_mutex_unlock(&stats_mutex);

    // Release the parking spot
    sem_post(&parking_sem);
}

// Getters

int get_waiting_cars(){
    pthread_mutex_lock(&stats_mutex);
    int count = waiting;
    pthread_mutex_unlock(&stats_mutex);
    return count;
}

int get_parked_cars(){
    pthread_mutex_lock(&stats_mutex);
    int count = parked;
    pthread_mutex_unlock(&stats_mutex);
    return count;
}

int get_completed_cars(){
    pthread_mutex_lock(&stats_mutex);
    int count = completed;
    pthread_mutex_unlock(&stats_mutex);
    return count;
}

double get_average_time(){
    pthread_mutex_lock(&stats_mutex);
    double average = (completed > 0) ? (total_wait / completed) : 0.0;
    pthread_mutex_unlock(&stats_mutex);
    return average;
}