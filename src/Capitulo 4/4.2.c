#include <stdio.h>
#include <pthread.h>

#define RED "\x1b[31m"
#define BLUE "\x1b[34m"
#define RESET "\x1b[0m"

struct char_print_params
{
    int count;
    char character;
    const char *color;
};

void *print_character(void *param)
{
    struct char_print_params *s = (struct char_print_params *)param;
    int x = s->count;
    while (x-- > 0)
        fprintf(stderr, "%s%c%s", s->color, s->character, RESET);
    return NULL;
}

/***
 * Problema: el main puede terminar antes que los hilos termine
 */
int main()
{
    pthread_t h1, h2;

    struct char_print_params h1_params;
    h1_params.count = 30000;
    h1_params.character = 'X';
    h1_params.color = RED;

    struct char_print_params h2_params = {20000, 'O', BLUE};

    pthread_create(&h1, NULL, &print_character, &h1_params);
    pthread_create(&h2, NULL, &print_character, &h2_params);

    return 0;
}