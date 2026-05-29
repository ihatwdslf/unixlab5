#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    int pid;
    long addr;

    // отримуємо від юзера PID і адресу змінної з writer'а
    printf("Enter PID: ");
    scanf("%d", &pid);
    printf("Enter address (hex): ");
    scanf("%lx", &addr);

    // відкриваємо пам'ять процесу через /proc
    char path[64];
    sprintf(path, "/proc/%d/mem", pid);
    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        perror("open failed");
        return 1;
    }

    int prev = -1;
    // безкінечно читаємо значення по адресі і показуємо зміни
    while (1) {
        int value;
        lseek(fd, addr, SEEK_SET);
        read(fd, &value, sizeof(value));

        if (value != prev) {
            printf("Memory changed: %d\n", value);
            prev = value;
        }
        sleep(1);
    }

    close(fd);
    return 0;
}
