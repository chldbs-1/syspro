#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <setjmp.h>

sigjmp_buf env;

void intHandler(int signo)
{
    const char message[] = "\nInterrupt\n";

    (void)signo;
    write(STDOUT_FILENO, message, sizeof(message) - 1);

    siglongjmp(env, 1);
}

int main(void)
{
    struct sigaction action;

    if (sigsetjmp(env, 1) != 0) {
        printf("Return due to interrupt\n");
        return 0;
    }

    action.sa_handler = intHandler;
    sigemptyset(&action.sa_mask);
    action.sa_flags = 0;

    if (sigaction(SIGINT, &action, NULL) == -1) {
        perror("sigaction");
        return 1;
    }

    printf("First pass\n");

    while (1) {
        printf("Loop\n");
        fflush(stdout);
        sleep(1);
    }

    return 0;
}
