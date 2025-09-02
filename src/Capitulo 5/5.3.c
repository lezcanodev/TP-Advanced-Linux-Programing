#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>

/* Union para semctl */
union semun
{
    int val;
    struct semid_ds *buf;
    unsigned short int *array;
    struct seminfo *__buf;
};

/* Inicializa un semáforo binario con valor 1 */
int binary_semaphore_initialize(int semid)
{
    union semun argument;
    unsigned short values[1];
    values[0] = 1;
    argument.array = values;
    return semctl(semid, 0, SETALL, argument);
}

int main()
{
    key_t key = 1234; // clave del semáforo
    int semid;

    // Crear semáforo binario
    semid = semget(key, 1, IPC_CREAT | 0666);
    if (semid < 0)
    {
        perror("semget");
        exit(1);
    }

    // Inicializarlo
    if (binary_semaphore_initialize(semid) < 0)
    {
        perror("semctl initialize");
        exit(1);
    }

    printf("Semaphore ID: %d initialized\n", semid);

    // Eliminar semáforo
    union semun ignored_argument;
    if (semctl(semid, 0, IPC_RMID, ignored_argument) < 0)
    {
        perror("semctl remove");
        exit(1);
    }

    printf("Semaphore deallocated\n");
    return 0;
}
