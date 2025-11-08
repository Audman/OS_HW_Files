#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int main()
{
    const char *filename = "log.txt";
    char input[256];
    char output[512];
    int fd;
    int bytes_read;
    int final_offset;

    fd = open(filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd == -1)
    {
        perror("open");
        return 1;
    }

    write(STDOUT_FILENO, "Enter log message: ", 19);
    bytes_read = read(STDIN_FILENO, input, sizeof(input) - 1);
    if (bytes_read <= 0)
    {
        perror("couldn't read input");
        close(fd);
        return 2;
    }
    input[bytes_read] = '\0';

    int len = snprintf(output, sizeof(output), "PID=%d: ", getpid());

    strncpy(output + len, input, sizeof(output) - len - 1);
    output[sizeof(output) - 1] = '\0';

    int total_len = len + bytes_read;
    if (output[total_len - 1] != '\n')
    {
        output[total_len] = '\n';
        output[total_len + 1] = '\0';
        total_len++;
    }

    if (write(fd, output, total_len) == -1)
    {
        perror("couldn't write");
        close(fd);
        return 3;
    }

    final_offset = lseek(fd, 0, SEEK_CUR);
    if (final_offset == -1)
    {
        perror("couldn't lseek");
    }
    else
    {
        printf("Final file offset: %d\n", final_offset);
    }

    close(fd);

    return 0;
}

/*
* lseek(fd, 0, SEEK_CUR) works with O_APPEND because:
* O_APPEND moves the pointer to the end before each write, but the position indicator still updates after writing.
* So it returns the offset after the last written byte.
*/
