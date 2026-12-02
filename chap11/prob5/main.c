#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>

volatile sig_atomic_t child_pid = 0;
volatile sig_atomic_t timed_out = 0;

void alarmHandler(int signo)
{
    (void)signo;

    timed_out = 1;

    if (child_pid > 0) {
        kill((pid_t)child_pid, SIGINT);
    }
}

int main(int argc, char *argv[])
{
    struct sigaction action;
    pid_t pid;
    int status;
    int limit;
    char *end;
    long value;

    if (argc < 3) {
        fprintf(stderr, "Usage: %s seconds command [arguments...]\n",
                argv[0]);
        return 1;
    }

    value = strtol(argv[1], &end, 10);

    if (*argv[1] == '\0' || *end != '\0' ||
        value <= 0 || value > 3600) {
        fprintf(stderr, "Error: enter seconds between 1 and 3600.\n");
        return 1;
    }

    limit = (int)value;

    action.sa_handler = alarmHandler;
    sigemptyset(&action.sa_mask);
    action.sa_flags = 0;

    if (sigaction(SIGALRM, &action, NULL) == -1) {
        perror("sigaction");
        return 1;
    }

    pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        execvp(argv[2], &argv[2]);

        perror(argv[2]);
        _exit(1);
    }

    child_pid = pid;
    alarm((unsigned int)limit);

    while (waitpid(pid, &status, 0) == -1) {
        if (errno != EINTR) {
            perror("waitpid");
            alarm(0);
            return 1;
        }
    }

    alarm(0);
    child_pid = 0;

    if (timed_out) {
        printf("[alarm] child process %d time out\n", pid);
    }

    printf("[%d] child process %d exit\n", getpid(), pid);

    return 0;
}
