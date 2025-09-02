#include <pthread.h>
#include <stdio.h>

void *compute_prime(void *param)
{
    int candidate = 2;
    int n = *((int *)param);

    while (1)
    {
        int factor;
        int is_prime = 1;
        /* Test primality by successive division. */
        for (factor = 2; factor < candidate; ++factor)
            if (candidate % factor == 0)
            {
                is_prime = 0;
                break;
            }
        /* Is this the prime number we're looking for? */
        if (is_prime)
        {
            if (--n == 0)
                /* Return the desired prime number as the thread return
               value. */
                return (void *)candidate;
        }
        ++candidate;
    }
    return NULL;
}

int main()
{
    pthread_t h1;
    int which_prime = 5000;
    int prime;
    pthread_create(&h1, NULL, &compute_prime, &which_prime);

    pthread_join(h1, (void *)&prime);
    printf("The %dth prime number is %d.\n", which_prime, prime);
    return 0;
}