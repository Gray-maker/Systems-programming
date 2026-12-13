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
        printf("Child Process (PID = %d)\n", getpid());
        printf("Executing 'date' command...\n");

        execl("/bin/date", "date", NULL);

        /* This executes only if exec() fails */
        perror("execl failed");
        exit(1);
    }
    else
    {
        printf("Parent Process (PID = %d)\n", getpid());

        wait(NULL);

        printf("Child process has finished.\n");
    }

    return 0;
}

