#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int main() {
    const char *filename = "sparse.bin";
    const char *start_data = "START";
    const char *end_data = "END";
    int fd;
    int file_size;

    fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("couldn't open for write");
        return 1;
    }
    write(fd, start_data, 5);

    // Seek 1 MB
    if (lseek(fd, 1024 * 1024, SEEK_CUR) == -1) {
        perror("couldn't do lseek");
        close(fd);
        return 2;
    }

    write(fd, end_data, 3);
    close(fd);

    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("couldn't open for read");
        return 3;
    }

    file_size = lseek(fd, 0, SEEK_END);
    printf("Apparent file size: %d bytes\n", file_size);
    printf("Expected size: >= %d bytes\n", 5 + 1024*1024 + 3);

    close(fd);

    return 0;
}

/*
* `du` is smaller because sparse files only allocate disk blocks for actual data.
* The 1 MB hole consumes no disk space, only the "START" and "END" portions are stored.
* Apparent size includes holes, while `du` shows actual disk usage.
*/
