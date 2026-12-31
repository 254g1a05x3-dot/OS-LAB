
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
