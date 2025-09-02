#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

typedef struct job
{
    char *job_name;
    struct job *next;
} job;

job *job_queue;

pthread_mutex_t job_queue_mutex;

sem_t job_queue_count;

void *func(void *args)
{
    while (1)
    {
        job *next_job;

        /* Wait on the job queue semaphore. If its value is positive,
 indicating that the queue is not empty, decrement the count by
 1. If the queue is empty, block until a new job is enqueued. */
        sem_wait(&job_queue_count);

        // lock mutex
        pthread_mutex_lock(&job_queue_mutex);
        if (job_queue == NULL)
        {
            next_job = NULL;
        }
        else
        {
            next_job = job_queue;
            job_queue = job_queue->next;
        }
        pthread_mutex_unlock(&job_queue_mutex);

        if (next_job == NULL)
        {
            break;
        }
        printf("process job: %s \n", next_job->job_name);
        free(next_job);
    }
}

void enqueue_job(job *new_job)
{
    pthread_mutex_lock(&job_queue_mutex);
    new_job->next = job_queue;
    job_queue = new_job;
    sem_post(&job_queue_count);
    pthread_mutex_unlock(&job_queue_mutex);
}

int main()
{
    int max_jobs = 5;
    int i_job = 1;
    job *prev_job = NULL;
    while (i_job <= max_jobs)
    {
        job *job1 = malloc(sizeof(job));
        job1->job_name = malloc(8);
        sprintf(job1->job_name, "Job %d ", i_job);

        if (prev_job != NULL)
        {
            prev_job->next = job1;
        }
        else
        {
            job_queue = job1;
        }

        prev_job = job1;
        i_job++;
    }

    /*Initialize the semaphore which counts jobs in the queue. Its
    initial value should be zero. */
    sem_init(&job_queue_count, 0, 5);

    int n = 3;
    pthread_t *threads = malloc(n * sizeof(pthread_t));

    int i;

    // crear los hilos
    for (i = 0; i < n; i++)
    {
        pthread_create(&threads[i], NULL, func, NULL);
    }

    printf("En 3 segundos llega otro trabajo...\n");
    sleep(3);
    job *new_job = malloc(sizeof(job));
    new_job->job_name = "nuevo trabajo encolado";
    enqueue_job(new_job);

    // esperar a los hilos
    for (i = 0; i < n; i++)
    {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&job_queue_count);
    free(threads);
    return 0;
}