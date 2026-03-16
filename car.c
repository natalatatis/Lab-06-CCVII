#include "car.h"
#include "parking.h"
#include "dashboard.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void *car_thread(void *arg){
    // Read car id
    int id = *((int *)arg);
    free(arg);

    // Log arrival
    char log_msg[100];
    snprintf(log_msg, sizeof(log_msg), "Car %d arrived", id);
    dashboard_log(log_msg);

    // Call parking enter
    double wait_time;
    parking_enter(id, &wait_time);

    // Log parking
    snprintf(log_msg, sizeof(log_msg), "Car %d parked after waiting %.2f seconds", id, wait_time);
    dashboard_log(log_msg);

    // Simulate parking duration
    sleep(rand() % 5 + 1); // Park for 1-5 seconds

    // Call parking leave
    parking_leave(id);

    // Log departure
    snprintf(log_msg, sizeof(log_msg), "Car %d left the parking", id);
    dashboard_log(log_msg);

    return NULL;
}