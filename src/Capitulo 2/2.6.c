#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>
/* Función proporcionada */
char *read_from_file(const char *filename, size_t length)
{
    char *buffer;
    int fd;
    ssize_t bytes_read;

    buffer = (char *)malloc(length);
    if (buffer == NULL)
        return NULL;

    fd = open(filename, O_RDONLY);
    if (fd == -1)
    {
        free(buffer);
        return NULL;
    }

    bytes_read = read(fd, buffer, length);
    if (bytes_read != length)
    {
        free(buffer);
        close(fd);
        return NULL;
    }

    close(fd);
    return buffer;
}

/* MAIN DE EJEMPLO */
int main()
{
    const char *filename = "test.txt";

    // Escribir algo de prueba en test.txt
    FILE *f = fopen(filename, "w");
    if (!f)
    {
        perror("fopen");
        return 1;
    }
    const char *text = "Ejemplo de lectura de archivo";
    fwrite(text, 1, strlen(text), f);
    fclose(f);

    size_t length = strlen(text);
    char *data = read_from_file(filename, length);

    if (data)
    {
        printf("Datos leídos (%zu bytes): %.*s\n", length, (int)length, data);
        free(data);
    }
    else
    {
        printf("Error al leer el archivo\n");
    }

    return 0;
}
