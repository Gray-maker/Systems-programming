#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main()
{
    pid_t pid;

    pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        return 1;
    }

    if (pid == 0)
    {
        printf("Child Process (PID = %d)\n", getpid());
        printf("Child is working...\n");

        sleep(3);

        printf("Child has finished.\n");
        exit(0);
    }
    else
    {
        printf("Parent is waiting for the child...\n");

        wait(NULL);

        printf("Child completed.\n");
        printf("Parent Process (PID = %d) continues.\n", getpid());
    }

    return 0;
}
