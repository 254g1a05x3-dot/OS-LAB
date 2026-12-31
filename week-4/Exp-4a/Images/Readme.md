# Experiment -4
# 4)Control the number of ports opened by the operating system with
# a) Semaphore 
# AIM: 
To simulate and control the number of ports opened by the operating system using a semaphore, ensuring that only a fixed number of threads can access the ports concurrently and preventing resource overuse in a multi-threaded environment.
# Source Code:

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_PORTS 5
#define NUM_THREADS 10

sem_t port_semaphore;

void *open_port(void *arg)
{
    int thread_id = *(int *)arg;

    // Acquire a port
    sem_wait(&port_semaphore);

    printf("Port opened by Thread %d\n", thread_id);

    // Simulate port usage
    sleep(2);

    printf("Port closed by Thread %d\n", thread_id);

    // Release the port
    sem_post(&port_semaphore);

    return NULL;
}

int main()
{
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Initialize semaphore
    sem_init(&port_semaphore, 0, MAX_PORTS);

    // Create 10 threads
    for (int i = 0; i < NUM_THREADS; i++)
    {
        thread_ids[i] = i + 1;
        pthread_create(&threads[i], NULL,
                       open_port, &thread_ids[i]);
    }

    // Wait for all threads
    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    // Destroy semaphore
    sem_destroy(&port_semaphore);

    return 0;
}
# Execution:
gcc exp4.c -o exp4
./exp4
# OUTPUT
![OUTPUT](4a.png)
# RESULT:
Thus, the C program to control the number of ports opened by the operating system using a counting semaphore was successfully executed. The semaphore allowed a maximum of 5 threads to access the ports simultaneously, while the remaining threads waited until a port became available.