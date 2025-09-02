#include <stdio.h>
#include <stdlib.h>

double reciprocal(int x)
{
    if (x == 0)
    {
        printf("Error: division by zero\n");
        return 0.0;
    }
    return 1.0 / x;
}

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        printf("Usage: %s <integer>\n", argv[0]);
        return 1;
    }

    int i = atoi(argv[1]);
    printf("The reciprocal of %d is %g\n", i, reciprocal(i));
    return 0;
}
