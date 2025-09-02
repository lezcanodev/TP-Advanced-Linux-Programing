#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>

typedef struct job
{
    char *job_name;
    struct job *next;
} job;

job *job_queue;

void *func(void *args)
{
    while (job_queue != NULL)
    {
        job *next_job = job_queue;

        job_queue = job_queue->next;
        printf("process job: %s \n", next_job->job_name);
        free(next_job);
    }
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

    int n = 2;
    pthread_t *threads = malloc(n * sizeof(pthread_t));

    int i;

    // crear los hilos
    for (i = 0; i < n; i++)
    {
        pthread_create(&threads[i], NULL, func, NULL);
    }

    // esperar a los hilos
    for (i = 0; i < n; i++)
    {
        pthread_join(threads[i], NULL);
    }

    free(threads);
    return 0;
}