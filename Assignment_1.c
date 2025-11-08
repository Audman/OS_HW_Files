#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

// printf
// write(STDOUT_FILENO, stuff, len(stuff));

int main()
{
    char src_path [256];
    char dest_path[256];
    char buffer   [4096];
    int bytes_read, bytes_written;
    int src_fd, dest_fd;
    int total_bytes = 0;

    // File 1
    write(STDOUT_FILENO, "Enter source file path:      ", 29); // printf doesn't work here
    bytes_read = read(STDIN_FILENO, src_path, sizeof(src_path) - 1);
    if (bytes_read <= 0)
    {
        perror("couldn't read source path");
        return 1;
    }
    src_path[bytes_read - 1] = '\0';

    // File 2
    write(STDOUT_FILENO, "Enter destination file path: ", 29);
    bytes_read = read(STDIN_FILENO, dest_path, sizeof(dest_path) - 1);
    if (bytes_read <= 0)
    {
        perror("couldn't read destination path");
        return 2;
    }
    dest_path[bytes_read - 1] = '\0';

    // Read 1
    src_fd = open(src_path, O_RDONLY);
    if (src_fd == -1)
    {
        perror("couldn't open the source file");
        return 3;
    }

    // Write 2
    dest_fd = open(dest_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dest_fd == -1)
    {
        perror("couldn't open the destination file");
        close(src_fd);
        return 4;
    }

    // Writing process
    while ((bytes_read = read(src_fd, buffer, sizeof(buffer))) > 0)
    {
        char *ptr = buffer;
        int remaining = bytes_read;

        while (remaining > 0)
        {
            bytes_written = write(dest_fd, ptr, remaining);
            if (bytes_written == -1)
            {
                perror("couldn't write");
                close(src_fd);
                close(dest_fd);
                return 5;
                // sudo rm -rf /*
            }
            remaining -= bytes_written;
            ptr += bytes_written;
            total_bytes += bytes_written;
        }
    }

    if (bytes_read == -1) {
        perror("couldn't read content");
        return 6;
    }

    char result[64];
    int len = snprintf(
        result,
        sizeof(result),
        "Copied %d bytes\n",
        total_bytes
    );
    write(STDOUT_FILENO, result, len);

    close(src_fd);
    close(dest_fd);

    return 0;

}
