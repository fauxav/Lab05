#include <stdio.h>                                   // for printf and perror
#include <fcntl.h>                                   // for open and the O_ flags
#include <unistd.h>                                  // for write and close
#include <string.h>                                  // for strlen
#include <errno.h>                                   // for error codes

int main() {
    int fd = open("output2.txt", O_CREAT | O_WRONLY, 0600); // make file if missing, open for writing only
    if (fd < 0) {                                    // open failed if fd is negative
        perror("Error reading file");                // print what went wrong
        return 1;
    }

    printf("File descriptor returned by open(): %d\n", fd); // usually 3 since 0,1,2 are taken

    char *message = "Hello CS3750!\n";               // the text we're gonna write
    ssize_t bytes_written = write(fd, message, strlen(message)); // write it, returns # of bytes written

    if (bytes_written < 0) {                         // negative = write failed
        perror("Error writing to file");
    } else {
        printf("Successfully wrote %ld bytes to file.\n", bytes_written); // should be 14 bytes
    }

    close(fd);                                       // close the file when done
    return 0;
}