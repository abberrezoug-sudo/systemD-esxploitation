
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

// Signal handler
void handle_sigint(int sig)
{
    printf("\nSIGINT received! Signal number: %d\n", sig);
}

int main()
{
    // Register the signal handler
    signal(SIGINT, handle_sigint);

    printf("Program is waiting for a signal...\n");

    while (1)
    {
        pause(); // Wait until a signal is received

        printf("Program continues execution...\n");
    }

    return 0;
}
