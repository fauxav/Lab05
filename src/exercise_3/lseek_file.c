#include <stdio.h>                                   // for perror
#include <fcntl.h>                                   // for open and the O_ flags
#include <unistd.h>                                  // for lseek, write, and close
#include <string.h>                                  // for strlen
#include <errno.h>                                   // for error codes

int main() {
    int fd = open("output1.txt", O_WRONLY);          // open existing file for writing only (no O_CREAT)
    if (fd < 0) {                                    // negative fd = open failed
        perror("Error opening file");                // print what went wrong
        return 1;
    }

    // Move to byte 6 from the beginning
    if (lseek(fd, 100, SEEK_SET) < 0) {                // jump the file offset to byte 6
        perror("Error using lseek");                 // negative = seek failed
        close(fd);                                   // still close the file before quitting
        return 1;
    }

    const char *overwrite = "XYZ";                   // the text that replaces whats there
    write(fd, overwrite, strlen(overwrite));         // writes 3 bytes starting at byte 6

    close(fd);                                       // close the file when done
    return 0;
}