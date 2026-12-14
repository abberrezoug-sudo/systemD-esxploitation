
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>

pid_t child_pid;

// Handler pour SIGUSR1
void handler_usr1(int sig)
{
    printf("Parent: SIGUSR1 signal received\n");
    fflush(stdout);
}

// Handler pour SIGINT (Ctrl+C)
void handler_int(int sig)
{
    printf("\nParent: interrupt received, terminating program\n");

    // Terminer le processus fils
    kill(child_pid, SIGTERM);

    // Attendre la fin du fils
    wait(NULL);

    exit(0);
}

int main()
{
    pid_t pid;

    // Installer le handler SIGUSR1
    signal(SIGUSR1, handler_usr1);

    // Installer le handler SIGINT
    signal(SIGINT, handler_int);

    // Creer le processus fils
    pid = fork();

    if (pid < 0)
    {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    // Processus fils
    if (pid == 0)
    {
        pid_t parent_pid = getppid();

        while (1)
        {
            sleep(3);

            kill(parent_pid, SIGUSR1);

            printf("Child: SIGUSR1 signal sent to parent\n");
            fflush(stdout);
        }
    }

    // Processus pere
    else
    {
        child_pid = pid;

        while (1)
        {
            pause();
        }
    }

    return 0;
}
