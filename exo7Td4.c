
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

// Handler for SIGINT
void handler(int sig)
{
    printf("\nSIGINT signal received\n");
}

int main()
{
    sigset_t set;
    sigset_t pending;

    // 1. Install SIGINT handler
    signal(SIGINT, handler);

    // 2. Create a signal set containing SIGINT
    sigemptyset(&set);
    sigaddset(&set, SIGINT);

    // 3. Block SIGINT
    sigprocmask(SIG_BLOCK, &set, NULL);

    // 4. Display message and wait 10 seconds
    printf("SIGINT is now blocked. Press Ctrl+C\n");
    fflush(stdout);

    sleep(10);

    // 5. Check if SIGINT is pending
    sigpending(&pending);

    if (sigismember(&pending, SIGINT) == 1)
    {
        printf("SIGINT is pending\n");
    }
    else
    {
        printf("SIGINT is not pending\n");
    }

    // 6. Unblock SIGINT
    printf("Unblocking SIGINT...\n");
    fflush(stdout);

    sigprocmask(SIG_UNBLOCK, &set, NULL);

    printf("SIGINT is now unblocked\n");

    return 0;
}
