#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/types.h>
#include <unistd.h>
/* We must define union semun ourselves. */
union semun
{
    int val;
    struct semid_ds *buf;
    unsigned short int *array;
    struct seminfo *__buf;
};
/* Obtain a binary semaphore's ID, allocating if necessary. */
int binary_semaphore_allocation(key_t key, int sem_flags)
{
    return semget(key, 1, sem_flags);
}
/* Deallocate a binary semaphore. All users must have finished their
 use. Returns -1 on failure. */
int binary_semaphore_deallocate(int semid)
{
    union semun ignored_argument;
    return semctl(semid, 1, IPC_RMID, ignored_argument);
}
int main()
{
    key_t key = 1234;
    int semid = binary_semaphore_allocation(key, IPC_CREAT | 0666);
    if (semid < 0)
    {
        perror("semget");
        exit(1);
    }
    printf("Semaphore ID: %d\n", semid);

    // Aquí se podrían usar operaciones P/V con semop

    // Liberar semáforo
    if (binary_semaphore_deallocate(semid) < 0)
    {
        perror("semctl");
        exit(1);
    }
    printf("Semaphore deallocated\n");
    return 0;
}