#include <stdio.h>
#include <unistd.h>
#include <signal.h>

volatile sig_atomic_t received_signal = 0;

void intHandler(int signo)
{
    received_signal = signo;
}

int main(void)
{
    if (signal(SIGINT, intHandler) == SIG_ERR) {
        perror("signal");
        return 1;
    }

    while (!received_signal) {
        pause();
    }

    printf("Interrupt signal\n");
    printf("Signal number: %d\n", received_signal);

    return 0;
}
