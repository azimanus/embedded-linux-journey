#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define DEVICE_PATH "/dev/smartdev"

#define SMARTDEV_IOC_MAGIC 's'

#define SMARTDEV_CLEAR     _IO(SMARTDEV_IOC_MAGIC, 1)
#define SMARTDEV_GET_LEN   _IOR(SMARTDEV_IOC_MAGIC, 2, int)
#define SMARTDEV_DEBUG_ON  _IO(SMARTDEV_IOC_MAGIC, 3)
#define SMARTDEV_DEBUG_OFF _IO(SMARTDEV_IOC_MAGIC, 4)

int main(int argc, char *argv[])
{
    int fd;
    int len;
    char buffer[256];

    if (argc < 2) {
        printf("Usage:\n");
        printf("  %s --write \"message\"\n", argv[0]);
        printf("  %s --read\n", argv[0]);
        printf("  %s --clear\n", argv[0]);
        printf("  %s --len\n", argv[0]);
        printf("  %s --debug-on\n", argv[0]);
        printf("  %s --debug-off\n", argv[0]);
        return 1;
    }

    fd = open(DEVICE_PATH, O_RDWR);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    if (strcmp(argv[1], "--write") == 0) {
        if (argc < 3) {
            printf("Missing message\n");
            close(fd);
            return 1;
        }

        if (write(fd, argv[2], strlen(argv[2])) < 0)
            perror("write");

    } else if (strcmp(argv[1], "--read") == 0) {
        memset(buffer, 0, sizeof(buffer));

        if (read(fd, buffer, sizeof(buffer) - 1) < 0)
            perror("read");
        else
            printf("%s\n", buffer);

    } else if (strcmp(argv[1], "--clear") == 0) {
        if (ioctl(fd, SMARTDEV_CLEAR) < 0)
            perror("ioctl clear");

    } else if (strcmp(argv[1], "--len") == 0) {
        if (ioctl(fd, SMARTDEV_GET_LEN, &len) < 0)
            perror("ioctl get len");
        else
            printf("Length: %d\n", len);

    } else if (strcmp(argv[1], "--debug-on") == 0) {
        if (ioctl(fd, SMARTDEV_DEBUG_ON) < 0)
            perror("ioctl debug on");

    } else if (strcmp(argv[1], "--debug-off") == 0) {
        if (ioctl(fd, SMARTDEV_DEBUG_OFF) < 0)
            perror("ioctl debug off");

    } else {
        printf("Unknown command: %s\n", argv[1]);
    }

    close(fd);
    return 0;
}