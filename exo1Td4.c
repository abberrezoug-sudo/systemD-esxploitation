
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void handler(int sig) {
    printf("\nError: Division by zero is not allowed!\n");
    exit(EXIT_FAILURE);
}

int main() {
    int number;
    int result;

    // Register signal handler
    signal(SIGFPE, handler);

    // Ask user to enter a number
    printf("Enter a number: ");
    scanf("%d", &number);

    // 
   int zero = 0;
result = number / zero;

    printf("Result = %d\n", result);

    return 0;
}
