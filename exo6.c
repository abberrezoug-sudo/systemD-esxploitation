
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t pid;
    int status;

    // Create child process
    pid = fork();

    if (pid < 0) {
        perror("Error creating child");
        exit(EXIT_FAILURE);
    }

    else if (pid == 0) {
        // Child process
        printf("Child process:\n");
        printf("My PID = %d\n", getpid());
        fflush(stdout);

        // Execute ls -l /
        char *args[] = {"ls", "-l", "/", NULL};

        execv("/bin/ls", args);

        // Executed only if execv fails
        perror("execv failed");
        exit(EXIT_FAILURE);
    }

    else {
        // Parent process
        printf("Parent process:\n");
        printf("My PID = %d\n", getpid());
        printf("Child PID = %d\n", pid);
        fflush(stdout);

        // Wait for child termination
        pid_t result = wait(&status);

        if (result == -1) {
            perror("wait failed");
            exit(EXIT_FAILURE);
        }

        printf("\nParent: wait() returned PID = %d\n", result);

        if (WIFEXITED(status)) {
            printf("Child exit status = %d\n",
                   WEXITSTATUS(status));
        }
    }

    return 0;
}	

