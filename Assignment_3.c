#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int main()
{
    char file_path[256];
    int fd;
    int file_size;
    int bytes_read;
    char buffer[1];

    write(STDOUT_FILENO, "Enter file path: ", 17);
    bytes_read = read(STDIN_FILENO, file_path, sizeof(file_path) - 1);
    if (bytes_read <= 0)
    {
        perror("couldn't read file path");
        return 1;
    }
    file_path[bytes_read - 1] = '\0';

    fd = open(file_path, O_RDONLY);
    if (fd == -1)
    {
        perror("open't"); // be unpredictable
        return 2;
    }

    file_size = lseek(fd, 0, SEEK_END);
    if (file_size == -1)
    {
        perror("couldn't do `lseek`");
        close(fd);
        return 3;
    }

    for (int pos = file_size - 1; pos >= 0; pos--)
    {
        if (lseek(fd, pos, SEEK_SET) == -1)
        {
            perror("couldn't do `lseek`");
            break;
        }
        if (read(fd, buffer, 1) == 1)
        {
            write(STDOUT_FILENO, buffer, 1);
        }
    }
    write(STDOUT_FILENO, "\n", 1);

    close(fd);

    return 0;
}
