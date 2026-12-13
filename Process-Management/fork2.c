#include <stdio.h>
#include <unistd.h>

int main()
{
    pid_t pid;

    printf("Before fork()\n");

    pid = fork();

    if (pid == 0)
    {
        printf("Child Process: PID = %d, Parent PID = %d\n",
               getpid(), getppid());
    }
    else
    {
        printf("Parent Process: PID = %d, Child PID = %d\n",
               getpid(), pid);
    }

    printf("This statement is executed by both processes.\n");

    return 0;
}
