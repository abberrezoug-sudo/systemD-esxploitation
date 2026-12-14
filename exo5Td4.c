
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>

int main()
{
    pid_t pid;

    // Creation du processus fils
    pid = fork();

    if (pid < 0)
    {
        perror("Erreur fork");
        exit(EXIT_FAILURE);
    }

    // Processus fils
    if (pid == 0)
    {
        printf("Child: My PID is %d\n", getpid());
        fflush(stdout);

        while (1)
        {
            printf("Child: hello\n");
            fflush(stdout);
            sleep(1);
        }
    }

    // Processus pere
    else
    {
        printf("Parent: Child created with PID = %d\n", pid);

        sleep(1);

        // Envoyer SIGSTOP
        printf("\nParent: Sending SIGSTOP to suspend the child...\n");
        kill(pid, SIGSTOP);

        sleep(3);

        // Envoyer SIGCONT
        printf("\nParent: Sending SIGCONT to resume the child...\n");
        kill(pid, SIGCONT);

        sleep(3);

        // Envoyer SIGKILL
        printf("\nParent: Sending SIGKILL to terminate the child...\n");
        kill(pid, SIGKILL);

        // Attendre la fin du fils
        wait(NULL);

        printf("\nParent: Child process terminated.\n");
    }

    return 0;
}
