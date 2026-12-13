#include <stdio.h>
#include <unistd.h>

int main()
{
    printf("Before exec()\n");

    execl("/bin/ls", "ls", "-l", NULL);

    printf("This line will never execute if exec() succeeds.\n");

    return 0;
}
