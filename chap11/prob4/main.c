#include <stdio.h>
#include <unistd.h>
#include <signal.h>

void sigint_handler(int signo)
{
    const char message[] =
        "\nsignal number 2\n"
        "press it again, Exit.\n";

    (void)signo;
    write(STDOUT_FILENO, message, sizeof(message) - 1);
}

int main(void)
{
    struct sigaction action;

    action.sa_handler = sigint_handler;
    sigfillset(&action.sa_mask);
    action.sa_flags = SA_RESETHAND;

    if (sigaction(SIGINT, &action, NULL) == -1) {
        perror("sigaction");
        return 1;
    }

    while (1) {
        printf("Type Ctrl-C!\n");
        sleep(1);
    }

    return 0;
}
