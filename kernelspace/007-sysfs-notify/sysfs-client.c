#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <poll.h>
#include <string.h>

#define SYSFS_TARGET "/sys/kernel/notify_demo/event_node"
#define READ_BUF_SIZE 256

int main(int argc, char *argv[]) {
    struct pollfd pfd;
    char read_buffer[READ_BUF_SIZE];
    int fd, retval;
    int event_counter = 0;

    /* Open the sysfs interface node target */
    fd = open(SYSFS_TARGET, O_RDONLY);
    if (fd < 0) {
        perror("Error: Failed to open target sysfs attribute node. Is the module loaded?");
        return EXIT_FAILURE;
    }

    printf("=========================================================\n");
    printf(" Launching Kernel Edge-Triggered Sysfs Monitoring Client \n");
    printf(" Targets: %s\n", SYSFS_TARGET);
    printf("=========================================================\n");

    /* Initial dummy read to populate tracking bounds and flush existing states */
    memset(read_buffer, 0, READ_BUF_SIZE);
    if (read(fd, read_buffer, READ_BUF_SIZE - 1) > 0) {
        printf("Current Baseline State: %s", read_buffer);
    }

    /* Configure tracking poll targets */
    pfd.fd = fd;
    pfd.events = POLLPRI | POLLERR; /* Listen explicitly for priority exceptions and structural errors */

    printf("Monitoring event bus loops active... Send writes via another console thread.\n\n");

    while (1) {
        /* Block execution indefinitely until the kernel issues an alert signal map */
        retval = poll(&pfd, 1, -1);
        
        if (retval < 0) {
            perror("Error: Core poll execution loop encountered error exception.");
            break;
        }

        /* Check if a priority event bitflag returned */
        if (pfd.revents & (POLLPRI | POLLERR)) {
            event_counter++;
            
            /* CRITICAL REQUIRED PATTERN: Rewind and read to reset wait queue conditions */
            lseek(fd, 0, SEEK_SET);
            
            memset(read_buffer, 0, READ_BUF_SIZE);
            int bytes_read = read(fd, read_buffer, READ_BUF_SIZE - 1);
            
            if (bytes_read > 0) {
                /* Strip potential duplicate trailing newlines for clean printing logs */
                if (read_buffer[bytes_read - 1] == '\n') {
                    read_buffer[bytes_read - 1] = '\0';
                }
                printf("[ALERT #%d] Kernel mutated state detected! Fresh Payload: \"%s\"\n", 
                       event_counter, read_buffer);
            }
        }
    }

    close(fd);
    return EXIT_SUCCESS;
}
