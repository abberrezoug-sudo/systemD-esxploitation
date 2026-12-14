
#include <stdio.h>
#include <pthread.h>

int T[100];
int n;
int sum = 0;

// Thread 1: Read array elements
void *thread1(void *arg)
{
    printf("Thread 1 ID: %lu\n", (unsigned long)pthread_self());

    printf("Enter the size of the array: ");
    scanf("%d", &n);

    printf("Enter the elements:\n");

    for (int i = 0; i < n; i++)
    {
        printf("T[%d] = ", i);
        scanf("%d", &T[i]);
    }

    pthread_exit(NULL);
}

// Thread 2: Calculate the sum
void *thread2(void *arg)
{
    printf("\nThread 2 ID: %lu\n", (unsigned long)pthread_self());

    sum = 0;

    for (int i = 0; i < n; i++)
    {
        sum += T[i];
    }

    printf("Sum calculated by Thread 2 = %d\n", sum);

    pthread_exit(NULL);
}

int main()
{
    pthread_t th1, th2;

    // Create Thread 1
    pthread_create(&th1, NULL, thread1, NULL);

    // Create Thread 2
    pthread_create(&th2, NULL, thread2, NULL);

    // Wait for Thread 1
    pthread_join(th1, NULL);

    // Wait for Thread 2
    pthread_join(th2, NULL);

    // Display final result
    printf("\nMain: Final sum = %d\n", sum);

    return 0;
}
