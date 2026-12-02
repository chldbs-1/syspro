#include <stdio.h>
#include <setjmp.h>

jmp_buf env;

void p2(void)
{
    int error = 1;

    if (error) {
        printf("Error\n");
        longjmp(env, 1);
    }
}

void p1(void)
{
    p2();
}

int main(void)
{
    if (setjmp(env) != 0) {
        printf("Exception handling after return due to error\n");
        return 0;
    }

    printf("First pass\n");

    p1();

    return 0;
}
