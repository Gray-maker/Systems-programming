/*
 * Question 2(b) - Race Conditions With Mutex Synchronization
 */

#include <stdio.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_DEPOSITS 10000
#define DEPOSIT_AMOUNT 1000

long long balance = 0;

// Declare a mutex
pthread_mutex_t mutex;

// Function executed by each thread
void *deposit(void *arg)
{
    for (int i = 0; i < NUM_DEPOSITS; i++)
    {
        pthread_mutex_lock(&mutex);

        balance += DEPOSIT_AMOUNT;

        pthread_mutex_unlock(&mutex);
    }

    pthread_exit(NULL);
}

int main()
{
    pthread_t threads[NUM_THREADS];

    // Initialize mutex
    pthread_mutex_init(&mutex, NULL);

    // Create four threads
    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_create(&threads[i], NULL, deposit, NULL);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    printf("Final Account Balance: KES %lld\n", balance);

    // Destroy mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}
