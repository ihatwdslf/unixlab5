#include <stdio.h>
#include <unistd.h>

int main() {
    int secret = 0;

    // виводимо адресу змінної — вона потрібна reader'у
    printf("PID: %d\n", getpid());
    printf("Address: %p\n", (void*)&secret);

    // читаємо значення з клавіатури і зберігаємо у змінну
    printf("Enter number: ");
    scanf("%d", &secret);

    // чекаємо — щоб reader встиг прочитати
    printf("Stored! Press Enter to change...\n");
    getchar(); getchar();

    // міняємо значення — reader має побачити зміну
    secret = secret * 2;
    printf("Changed to: %d\n", secret);

    printf("Press Enter to exit...\n");
    getchar();
    return 0;
}
