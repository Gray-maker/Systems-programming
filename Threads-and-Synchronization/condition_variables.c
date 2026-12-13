/*
 * Question 4 - Thread Synchronization Using Condition Variables
 */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#define NUM_DEPARTMENTS 4
int completedDepartments = 0;
pthread_mutex_t mutex;
pthread_cond_t condition;
char *departments[NUM_DEPARTMENTS] = {
    "Computer Science",
    "Information Technology",
    "Software Engineering",
    "Computer Engineering"
};
// Department Thread
void *processMarks(void *arg)
{
    int index = *((int *)arg);
    printf("%s Department: Processing marks...\n", departments[index]);
    sleep(2);
    printf("%s Department: Marks submitted successfully.\n",
           departments[index]);
    pthread_mutex_lock(&mutex);
    completedDepartments++;
    if (completedDepartments == NUM_DEPARTMENTS)
    {
        pthread_cond_signal(&condition);
    }
    pthread_mutex_unlock(&mutex);
    pthread_exit(NULL);
}
// Reporting Thread
void *generateReport(void *arg)
{
    pthread_mutex_lock(&mutex);
    while (completedDepartments < NUM_DEPARTMENTS)
    {
        pthread_cond_wait(&condition, &mutex);
    }
    printf("\n=======================================\n");
    printf("FINAL CLASS REPORT GENERATED SUCCESSFULLY\n");
    printf("All departments have submitted marks.\n");
    printf("=======================================\n");
    pthread_mutex_unlock(&mutex);
    pthread_exit(NULL);
}
int main()
{
    pthread_t departmentThreads[NUM_DEPARTMENTS];
    pthread_t reportThread;
    int departmentID[NUM_DEPARTMENTS];
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&condition, NULL);
    // Create reporting thread
    pthread_create(&reportThread, NULL, generateReport, NULL);
    // Create department threads
    for (int i = 0; i < NUM_DEPARTMENTS; i++)
    {
        departmentID[i] = i;

        pthread_create(&departmentThreads[i],
                       NULL,
                       processMarks,
                       &departmentID[i]);
    }

    // Wait for department threads
    for (int i = 0; i < NUM_DEPARTMENTS; i++)
    {
        pthread_join(departmentThreads[i], NULL);
    }
    // Wait for reporting thread
    pthread_join(reportThread, NULL);
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&condition);
    return 0;
}
