#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/input.h>

int main() {
    // відкриваємо пристрій клавіатури
    int fd = open("/dev/input/event2", O_RDONLY);
    if (fd < 0) {
        perror("open failed");
        return 1;
    }

    printf("Listening for keys... (Ctrl+C to stop)\n");

    // таблиця відповідності кодів клавіш до символів
    const char* keys[] = {
        "", "ESC", "1", "2", "3", "4", "5", "6", "7", "8", "9", "0",
        "-", "=", "BACKSPACE", "TAB", "q", "w", "e", "r", "t", "y",
        "u", "i", "o", "p", "[", "]", "ENTER", "CTRL", "a", "s", "d",
        "f", "g", "h", "j", "k", "l", ";", "'", "`", "SHIFT", "\\",
        "z", "x", "c", "v", "b", "n", "m", ",", ".", "/", "SHIFT",
        "*", "ALT", " "
    };

    struct input_event ev;
    // читаємо події клавіатури в циклі
    while (read(fd, &ev, sizeof(ev)) > 0) {
        // type==1 це клавіша, value==1 це натискання (не відпускання)
        if (ev.type == 1 && ev.value == 1) {
            if (ev.code < 58)
                printf("Key: %s\n", keys[ev.code]);
        }
    }

    close(fd);
    return 0;
}
