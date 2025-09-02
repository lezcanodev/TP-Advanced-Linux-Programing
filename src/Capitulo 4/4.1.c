#include <stdio.h>
#include <pthread.h>

#define RED "\x1b[31m"
#define BLUE "\x1b[34m"
#define RESET "\x1b[0m"

void *print_xs(void *unused)
{
    while (1)
        fputs(BLUE "x" RESET, stderr);
    return NULL;
}

int main()
{
    pthread_t thread_id;
    pthread_create(&thread_id, NULL, &print_xs, NULL);
    while (1)
        fputs(RED "o" RESET, stderr);
    return 0;
}