/*
 * Question 1 - Thread Creation and Management
 * This program demonstrates:
 * 1. Creating five worker threads.
 * 2. Passing task numbers as arguments.
 * 3. Displaying thread IDs and task information.
 * 4. Waiting for all threads using pthread_join().
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Function executed by each worker thread
void *workerTask(void *arg)
{
    int taskNumber = *((int *)arg);

    printf("Thread ID: %lu\n", (unsigned long)pthread_self());
    printf("Task Number: %d\n", taskNumber);
    printf("Task %d has started execution.\n\n", taskNumber);

    sleep(1); // Simulate task execution

    pthread_exit(NULL);
}

int main()
{
    pthread_t threads[5];
    int taskNumbers[5];

    // Create five worker threads
    for (int i = 0; i < 5; i++)
    {
        taskNumbers[i] = i + 1;

        if (pthread_create(&threads[i], NULL, workerTask, &taskNumbers[i]) != 0)
        {
            printf("Error creating thread %d\n", i + 1);
            return 1;
        }
    }

    // Wait for all worker threads to finish
    for (int i = 0; i < 5; i++)
    {
        pthread_join(threads[i], NULL);
    }

    printf("All scheduled tasks have completed successfully.\n");

    return 0;
}
