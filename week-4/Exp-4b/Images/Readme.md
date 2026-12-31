# 4. Control the number of ports opened by the operating system with
# b) Monitors 
# AIM:
To simulate and control the number of ports opened by multiple processes in an operating system using Monitor-based synchronization, ensuring mutual exclusion and preventing resource over-allocation.
# Source Code:

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_OPEN_PORTS 5
#define TOTAL_THREADS 10

// Monitor structure
typedef struct {
    int available_ports;
    pthread_mutex_t mutex;
    pthread_cond_t condition;
} PortMonitor;

PortMonitor monitor;

// Initialize monitor
void init_monitor() {
    monitor.available_ports = MAX_OPEN_PORTS;
    pthread_mutex_init(&monitor.mutex, NULL);
    pthread_cond_init(&monitor.condition, NULL);
}

// Open port
void open_port(int thread_id) {
    pthread_mutex_lock(&monitor.mutex);

    while (monitor.available_ports == 0) {
        printf("Thread %d waiting for a port...\n", thread_id);
        pthread_cond_wait(&monitor.condition, &monitor.mutex);
    }

    monitor.available_ports--;

    printf("Thread %d opened a port. Available ports: %d\n",
           thread_id, monitor.available_ports);

    pthread_mutex_unlock(&monitor.mutex);
}

// Close port
void close_port(int thread_id) {
    pthread_mutex_lock(&monitor.mutex);

    monitor.available_ports++;

    printf("Thread %d closed a port. Available ports: %d\n",
           thread_id, monitor.available_ports);

    pthread_cond_signal(&monitor.condition);

    pthread_mutex_unlock(&monitor.mutex);
}

// Thread function
void *port_handler(void *arg) {
    int thread_id = *(int *)arg;

    open_port(thread_id);

    sleep(2);

    close_port(thread_id);

    return NULL;
}

int main() {
    pthread_t threads[TOTAL_THREADS];
    int thread_ids[TOTAL_THREADS];

    init_monitor();

    // Create 10 threads
    for (int i = 0; i < TOTAL_THREADS; i++) {
        thread_ids[i] = i + 1;

        pthread_create(&threads[i], NULL,
                       port_handler, &thread_ids[i]);
    }

    // Wait for all threads
    for (int i = 0; i < TOTAL_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy synchronization objects
    pthread_mutex_destroy(&monitor.mutex);
    pthread_cond_destroy(&monitor.condition);

    printf("\nAll threads completed successfully.\n");

    return 0;
}
# Execution:
gcc exp4b.c -o exp4b -pthread
./exp4b
# OUTPUT:
![OUTPUT](4b.png)
# RESULT:
Thus, the program to control the number of ports opened by multiple threads using monitor-based synchronization was successfully implemented and executed.