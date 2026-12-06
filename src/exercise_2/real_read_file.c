#include <stdio.h>                                   // for printf and perror
#include <fcntl.h>                                   // for open and the O_ flags
#include <unistd.h>                                  // for read and close
#include <errno.h>                                   // for error codes

int main() {
    int fd = open("output1.txt", O_RDONLY);          // open the file for reading only
    if (fd < 0) {                                    // negative fd = open failed (like file doesnt exist)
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
    printf("read() returned: %ld\n", bytes_read);    // how many bytes we actually got

    buffer[bytes_read] = '\0';  // Null-terminate to safely print
    printf("File contents:\n%s\n", buffer);          // print what was read

    close(fd);                                       // close the file when done
    return 0;
}