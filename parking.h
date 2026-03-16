#ifndef PARKING_H
#define PARKING_H

#include <semaphore.h>

void parking_init(int spots);

void parking_enter(int car_id, double *wait_time);

void parking_leave(int car_id);

int get_waiting_cars();
int get_parked_cars();
int get_completed_cars();
double get_average_time();

#endif