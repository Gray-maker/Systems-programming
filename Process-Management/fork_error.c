#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
    pid_t pid;

    pid = fork();

    if (pid < 0)
    {
        perror("fork failed");
        return 1;
    }

    if (pid == 0)
    {
        printf("Child Process\n");
        printf("PID = %d\n", getpid());

        sleep(10);   /* Keeps the child running for 10 seconds */

        printf("Child exiting...\n");
    }
    else
    {
        printf("Parent Process\n");
        printf("PID = %d\n", getpid());

        wait(NULL);

        printf("Parent exiting...\n");
    }

    return 0;
}
