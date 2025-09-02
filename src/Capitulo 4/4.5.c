#include <pthread.h>
#include <stdio.h>

#define SIZE 32

void *thread_function()
{
    char fractal[SIZE][SIZE];

    for (int y = 0; y < SIZE; y++)
        for (int x = 0; x < SIZE; x++)
            fractal[y][x] = ((x & y) == 0) ? '*' : ' ';

    for (int y = 0; y < SIZE; y++)
    {
        for (int x = 0; x < SIZE; x++)
            fputc(fractal[y][x], stderr);
        fputc('\n', stderr);
    }

    return NULL;
}

int main()
{
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);

    pthread_t h1;
    pthread_create(&h1, NULL, &thread_function, NULL);

    pthread_attr_destroy(&attr);

    /* Do work here... */
    thread_function();
    return 0;
}