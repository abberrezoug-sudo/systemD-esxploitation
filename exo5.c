
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t pid;

    // Create child process
    pid = fork();

    if (pid < 0) {
        printf("Error creating child process\n");
        exit(EXIT_FAILURE);
    }

    else if (pid == 0) {
        // Child process
        printf("Child process: My PID is %d\n", getpid());

        sleep(10);

        printf("Child process: Finished waiting\n");

        return 0;
    }

    else {
        // Parent process
        pid_t result;

        result = wait(NULL);

        if (result == -1) {
            exit(EXIT_FAILURE);
        }

        else if (result > 0) {
            printf("Parent process: Child PID %d has terminated\n", result);
        }
    }

    return 0;
}
