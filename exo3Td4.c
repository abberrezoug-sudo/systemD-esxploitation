
#include <stdio.h>
#include <signal.h>
#include <unistd.h>

// Signal handler
void handler(int sig)
{
    printf("\nTime is up!\n");
}

int main()
{
    // Handle SIGALRM
    signal(SIGALRM, handler);

    // Set alarm for 10 seconds
    alarm(10);

    printf("Waiting for 10 seconds...\n");

    // Wait for the alarm signal
    pause();

    printf("Program continues execution.\n");

    return 0;
}
