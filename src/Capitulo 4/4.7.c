#include <pthread.h>
#include <stdio.h>
#include <malloc.h>

static pthread_key_t thread_log_key;

void write_to_thread_log(char *message)
{
    FILE *thread_log = (FILE *)pthread_getspecific(thread_log_key);
    fprintf(thread_log, "%s\n", message);
}

void close_thread_log(void *thread_log)
{
    fclose((FILE *)thread_log);
}

void *thread_function(void *args)
{
    char thread_log_filename[20];
    FILE *thread_log;

    sprintf(thread_log_filename, "thread_%d.log", (int)pthread_self());

    thread_log = fopen(thread_log_filename, "w");

    pthread_setspecific(thread_log_key, thread_log);

    char msg[100];
    sprintf(msg, "Thread starting. %d", (int)pthread_self());
    write_to_thread_log(msg);

    return NULL;
}

int main()
{
    int i;
    pthread_t threads[5];
    /* Create a key to associate thread log file pointers in
    thread-specific data. Use close_thread_log to clean up the file
    pointers. */
    pthread_key_create(&thread_log_key, close_thread_log);
    /* Create threads to do the work. */
    for (i = 0; i < 5; ++i)
        pthread_create(&(threads[i]), NULL, thread_function, NULL);
    /* Wait for all threads to finish. */
    for (i = 0; i < 5; ++i)
        pthread_join(threads[i], NULL);

    return 0;
}