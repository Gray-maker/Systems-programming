/*
 * Question 2(a) - Race Conditions Without Synchronization
 * CCS 3105 - Systems Programming
 */

#include <stdio.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_DEPOSITS 10000
#define DEPOSIT_AMOUNT 1000

long long balance = 0;

// Function executed by each thread
void *deposit(void *arg)
{
    for (int i = 0; i < NUM_DEPOSITS; i++)
    {
        balance += DEPOSIT_AMOUNT;
    }

    pthread_exit(NULL);
}

int main()
{
    pthread_t threads[NUM_THREADS];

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

    return 0;
}
