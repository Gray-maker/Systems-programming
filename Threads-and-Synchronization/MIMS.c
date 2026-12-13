/*
 * Question 5 - Multithreaded Inventory Management System
 */

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#define NUM_CATEGORIES 4
// Inventory structure
typedef struct
{
    char category[30];
    int stock;
} Inventory;
// Shared inventory data
Inventory inventory[NUM_CATEGORIES] = {
    {"Electronics", 100},
    {"Groceries", 200},
    {"Clothing", 150},
    {"Stationery", 80}
};
// Mutex
pthread_mutex_t mutex;
// Total updates performed
int totalUpdates = 0;
// Worker thread
void *updateInventory(void *arg)
{
    int index = *((int *)arg);
    pthread_mutex_lock(&mutex);
    printf("\nCategory: %s\n", inventory[index].category);
    printf("Current Stock: %d\n", inventory[index].stock);
    inventory[index].stock += 20;
    totalUpdates++;
    printf("Updated Stock: %d\n", inventory[index].stock);
    pthread_mutex_unlock(&mutex);
    sleep(2);
    pthread_exit(NULL);
}
int main()
{
    pthread_t threads[NUM_CATEGORIES];
    int ids[NUM_CATEGORIES];
    pthread_mutex_init(&mutex, NULL);
    // Create worker threads
    for (int i = 0; i < NUM_CATEGORIES; i++)
    {
        ids[i] = i;
        pthread_create(&threads[i],
                       NULL,
                       updateInventory,
                       &ids[i]);
    }
    // Wait for all threads
    for (int i = 0; i < NUM_CATEGORIES; i++)
    {
        pthread_join(threads[i], NULL);
    }
    printf("\n====================================\n");
    printf("FINAL INVENTORY SUMMARY\n");
    printf("====================================\n");
    for (int i = 0; i < NUM_CATEGORIES; i++)
    {
        printf("%s : %d\n",
               inventory[i].category,
               inventory[i].stock);
    }
    printf("\nTotal Stock Updates Performed: %d\n", totalUpdates);
    printf("Inventory synchronization completed successfully.\n");
    pthread_mutex_destroy(&mutex);
    return 0;
}
