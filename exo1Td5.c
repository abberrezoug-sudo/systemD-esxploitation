
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

char finalString[100];

void *threadFunction(void *arg)
{
    char name[50];

    // Ask the user to enter a string
    printf("Enter a string: ");
    scanf("%49s", name);

    // Concatenate Hello with the entered string
    strcpy(finalString, "Hello ");
    strcat(finalString, name);

    // Display the result and Thread ID
    printf("\nThread ID: %lu\n", (unsigned long)pthread_self());
    printf("Result: %s\n", finalString);

    pthread_exit(NULL);
}

int main()
{
    pthread_t thread;

    // Create the thread
    pthread_create(&thread, NULL, threadFunction, NULL);

    // Wait for the thread to finish
    pthread_join(thread, NULL);

    // Display process ID and final string
    printf("\nMain Process PID: %d\n", getpid());
    printf("Final String: %s\n", finalString);

    return 0;
}
