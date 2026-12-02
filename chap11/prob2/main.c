#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

void alarmHandler(int signo)
{
    const char message[] = "Wake up\n";

    (void)signo;
    write(STDOUT_FILENO, message, sizeof(message) - 1);
    _exit(0);
}

int main(void)
{
    int i = 0;

    if (signal(SIGALRM, alarmHandler) == SIG_ERR) {
        perror("signal");
        return 1;
    }

    alarm(5);

    while (1) {
        sleep(1);
        i++;
        printf("%d second\n", i);
    }

    return 0;
}
