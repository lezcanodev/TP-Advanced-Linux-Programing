#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/syscall.h>

void *thread_function(void *arg)
{
    fprintf(stderr, "child thread pid is %d  / %lu\n", (int)getpid(), (unsigned long)pthread_self());
    printf("tid: %ld\n", syscall(SYS_gettid));
    /* Spin forever. */
    while (1)
        ;
    return NULL;
}
int main()
{
    pthread_t thread;
    fprintf(stderr, "main thread pid is %d\n", (int)getpid());
    pthread_create(&thread, NULL, &thread_function, NULL);
    /* Spin forever. */
    while (1)
        pause();
    return 0;
}
