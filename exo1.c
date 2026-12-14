
#include <stdio.h>
#include <stdlib.h>

#define MAX 12

int ab = 3;
const int cn = 5;
extern int vex;

int main()
{
    int xyz;
    xyz = MAX;
    printf("Hello: %d\n", ab + cn + vex + xyz);
    exit(EXIT_SUCCESS);
}
