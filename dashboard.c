#include "dashboard.h"
#include "parking.h"
#include <ncurses.h>
#include <string.h>
#include <pthread.h>

static pthread_mutex_t log_mutex = PTHREAD_MUTEX_INITIALIZER;

// Define log storage
char logs[20][100];
int log_index = 0;

void dashboard_init(){
    // Start ncurses
    initscr();
    // Disable terminal echo
    noecho();
    // Hide cursor
    curs_set(0);
}

void dashboard_log(const char *msg)
{
    pthread_mutex_lock(&log_mutex);
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    char timestamp[64];
    strftime(timestamp, sizeof(timestamp), "[%a %b %d %H:%M:%S %Y]", t);

    snprintf(logs[log_index % 20], 100, "%s %s", timestamp, msg);

    log_index++;
    pthread_mutex_unlock(&log_mutex);
}

void dashboard_update(){
    // Clear screen
    clear();
    // Print titile
    mvprintw(0, 0, "Parking Lot Dashboard");

    // Get values from parking module
    int waiting = get_waiting_cars();
    int parked = get_parked_cars();
    int completed = get_completed_cars();
    double avg_time = get_average_time();

    // Print stats
    mvprintw(2, 0, "Waiting Cars: %d", waiting);
    mvprintw(3, 0, "Parked Cars: %d", parked);
    mvprintw(4, 0, "Completed Cars: %d", completed);
    mvprintw(5, 0, "Average Wait Time: %.2f seconds", avg_time);

    pthread_mutex_lock(&log_mutex);
    // Print logs
    mvprintw(7, 0, "Logs:");
    for (int i = 0; i < 20 && i < log_index; i++) {
        int index = (log_index - i - 1 + 20) % 20;
        mvprintw(8 + i, 0, "%s", logs[index]);
    }
    pthread_mutex_unlock(&log_mutex);

    // Refresh screen
    refresh();
}

void dashboard_close(){
    // Wait for key press
    getch();
    // End ncurses
    endwin();
}