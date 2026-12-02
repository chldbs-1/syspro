#include <stdio.h>
#include <unistd.h>
#include <signal.h>

typedef void (*handler_t)(int);

handler_t signal(int signo, handler_t handler)
{
    struct sigaction new_action;
    struct sigaction old_action;

    new_action.sa_handler = handler;
    sigemptyset(&new_action.sa_mask);
    new_action.sa_flags = 0;

    if (sigaction(signo, &new_action, &old_action) == -1) {
        return SIG_ERR;
    }

    return old_action.sa_handler;
}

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
