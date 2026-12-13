#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main()
{
    int fd;
    char buffer[1024];
    char input[512];
    ssize_t bytesRead;

    /* Create the file if it does not exist */
    fd = open("records.txt", O_CREAT | O_RDWR, 0644);

    if (fd == -1)
    {
        perror("Error creating/opening file");
        return 1;
    }

    /* Accept user input */
    printf("Enter text to store in the file:\n");
    fgets(input, sizeof(input), stdin);

    /* Write to the file */
    write(fd, input, strlen(input));

    /* Return to beginning of file */
    lseek(fd, 0, SEEK_SET);

    /* Read the stored contents */
    bytesRead = read(fd, buffer, sizeof(buffer) - 1);

    if (bytesRead == -1)
    {
        perror("Error reading file");
        close(fd);
        return 1;
    }

    buffer[bytesRead] = '\0';

    printf("\nContents of the file:\n");
    printf("%s", buffer);

    /* Append additional information */
    lseek(fd, 0, SEEK_END);

    char extra[] = "This information was appended.\n";

    write(fd, extra, strlen(extra));

    /* Close file */
    close(fd);

    printf("\nAdditional information appended successfully.\n");

    return 0;
}
