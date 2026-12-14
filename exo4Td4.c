
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>

int k;

void segv(int sig)
{
    printf("SIGSEGV signal %d received; %d caused the memory access violation\n",
           SIGSEGV, k);

    exit(EXIT_FAILURE);
}

int main()
{
    signal(SIGSEGV, segv);

    char *buffer[2] = {"Hello1", "Hello2"};

    for (k = 0; ; k++)
    {
        printf("%s num %d\n", buffer[k], k);
    }

    return 0;
}
