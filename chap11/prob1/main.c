#include <stdio.h>
#include <unistd.h>

int main(void)
{
    int i = 0;

    alarm(5);

    printf("Loop start\n");

    while (1) {
        sleep(1);
        i++;
        printf("%d second\n", i);
    }

    return 0;
}
