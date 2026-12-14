#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    pid_t pid;

    pid = fork();

    if (pid < 0) {
        // Error: process creation failed
        printf("Error: Failed to create child process.\n");
        exit(1);
    }
    else if (pid == 0) {
        // Child process
        printf("This is the child process.\n");
    }
    else {
        // Parent process
        printf("This is the parent process.\n");
        printf("Child process PID: %d\n", pid);
    }

    return 0;
}