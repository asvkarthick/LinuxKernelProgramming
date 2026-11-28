#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define PROC_NODE "/proc/slab_lab_trigger"

int main() {
    int fd;
    char buffer[512];
    ssize_t bytes_read;

    printf("[Userspace-App] Connecting to Custom Slab Module Controller...\n");

    fd = open(PROC_NODE, O_RDONLY);
    if (fd < 0) {
        perror("Error: Cannot find kernel module proc node. Is my_slab_lab loaded?");
        return -1;
    }

    /* Extract the formatted kernel data snapshot stream */
    while ((bytes_read = read(fd, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0';
        printf("%s", buffer);
    }

    close(fd);
    printf("[Userspace-App] Verification complete.\n");
    return 0;
}
