#include <stdio.h>                                   // for printf and perror
#include <fcntl.h>                                   // for open and the O_ flags
#include <unistd.h>                                  // for read and close
#include <errno.h>                                   // for error codes

int main() {
    int fd = open("secret.txt", O_RDONLY);           // open secret.txt for reading only
    if (fd < 0) {                                    // negative fd = open failed (no file or no permission)
        perror("open failed");                       // print what went wrong
        return 1;
    }

    char buffer[100];                                // space to hold what we read
    ssize_t bytes_read = read(fd, buffer, sizeof(buffer) - 1); // read up to 99 bytes, leave room for '\0'
    if (bytes_read < 0) {                            // negative = read failed
        perror("Error reading file");
        close(fd);                                   // still close the file before quitting
        return 1;
    }

    buffer[bytes_read] = '\0';  // Null-terminate to safely print
    printf("File contents:\n%s\n", buffer);          // print what was read

    close(fd);                                       // close the file when done
    return 0;
}