#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

int thread_flag;
pthread_cond_t thread_flag_cv;
pthread_mutex_t thread_flag_mutex;

void initialize_flag()
{
    thread_flag = 0;
    pthread_mutex_init(&thread_flag_mutex, NULL);
    pthread_cond_init(&thread_flag_cv, NULL);
}

void *thread_function(void *args)
{

    while (1)
    {

        pthread_mutex_lock(&thread_flag_mutex);
        while (!thread_flag)
            pthread_cond_wait(&thread_flag_cv, &thread_flag_mutex);
        pthread_mutex_unlock(&thread_flag_mutex);

        sleep(1);
        printf("Señal detectada\n");
        break;
    }

    return NULL;
}

/* Sets the value of the thread flag to FLAG_VALUE. */
void set_thread_flag(int flag_value)
{
    /* Protect the flag with a mutex lock. */
    pthread_mutex_lock(&thread_flag_mutex);
    thread_flag = flag_value;
    pthread_cond_signal(&thread_flag_cv);
    pthread_mutex_unlock(&thread_flag_mutex);
}

int main()
{
    pthread_t t1, t2;
    initialize_flag();
    pthread_create(&t1, NULL, thread_function, NULL);
    pthread_create(&t2, NULL, thread_function, NULL);
    set_thread_flag(1);
    sleep(1);
    set_thread_flag(2);
    sleep(1);
    set_thread_flag(-1);

    pthread_join(t1, NULL);
    return 0;
}