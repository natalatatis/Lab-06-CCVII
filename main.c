#include <pthread.h>
#include "dashboard.h"
#include "parking.h"
#include "car.h"
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define TOTAL_CARS 10
#define PARKING_SPOTS 10

int main() {
    srand(time(NULL));
    parking_init(PARKING_SPOTS);
    dashboard_init();

    for (int i = 0; i < TOTAL_CARS; i++) {
        int *car_id = malloc(sizeof(int));
        *car_id = i + 1;
        pthread_t tid;
        pthread_create(&tid, NULL, car_thread, car_id);
        
        usleep(300000); // Stagger car arrivals
    }

    while (get_completed_cars() < TOTAL_CARS) {
    dashboard_update();
    usleep(200000);
}
    dashboard_update();
    dashboard_close();
    return 0;
}