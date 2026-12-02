#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void)
{
    pid_t pid1, pid2;
    int count1 = 0;
    int count2 = 0;

    pid1 = fork();

    if (pid1 < 0) {
        perror("fork");
        return 1;
    }

    if (pid1 == 0) {
        while (1) {
            sleep(1);
            printf("child [1] execute: %d\n", ++count1);
            fflush(stdout);
        }
    }

    pid2 = fork();

    if (pid2 < 0) {
        perror("fork");
        kill(pid1, SIGKILL);
        waitpid(pid1, NULL, 0);
        return 1;
    }

    if (pid2 == 0) {
        while (1) {
            sleep(1);
            printf("child [2] execute: %d\n", ++count2);
            fflush(stdout);
        }
    }

    sleep(2);
    kill(pid1, SIGSTOP);

    sleep(2);
    kill(pid1, SIGCONT);

    sleep(2);
    kill(pid2, SIGSTOP);

    sleep(2);
    kill(pid2, SIGCONT);

    sleep(2);
    kill(pid1, SIGKILL);
    kill(pid2, SIGKILL);

    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);

    return 0;
}
