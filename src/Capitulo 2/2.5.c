#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* A handle for a temporary file created with write_temp_file. In
 this implementation, it's just a file descriptor. */
typedef int temp_file_handle;

/* Writes LENGTH bytes from BUFFER into a temporary file. The
 temporary file is immediately unlinked. Returns a handle to the
 temporary file. */
temp_file_handle write_temp_file(char *buffer, size_t length)
{
    char temp_filename[] = "/tmp/temp_file.XXXXXX";
    int fd = mkstemp(temp_filename);
    unlink(temp_filename); // remove immediately
    write(fd, &length, sizeof(length));
    write(fd, buffer, length);
    return fd;
}

/* Reads the contents of a temporary file TEMP_FILE created with
 write_temp_file. The return value is a newly allocated buffer of
 those contents, which the caller must deallocate with free.
 *LENGTH is set to the size of the contents, in bytes. The
 temporary file is removed. */
char *read_temp_file(temp_file_handle temp_file, size_t *length)
{
    char *buffer;
    int fd = temp_file;
    lseek(fd, 0, SEEK_SET);
    read(fd, length, sizeof(*length));
    buffer = (char *)malloc(*length);
    read(fd, buffer, *length);
    close(fd);
    return buffer;
}

/* MAIN DE EJEMPLO */
int main()
{
    char data[] = "Este es un ejemplo de prueba";
    size_t length = strlen(data);

    // Escribir datos en archivo temporal
    temp_file_handle handle = write_temp_file(data, length);

    // Leer datos del archivo temporal
    size_t read_length;
    char *read_data = read_temp_file(handle, &read_length);

    // Mostrar datos leídos
    printf("Datos leídos (%zu bytes): %.*s\n", read_length, (int)read_length, read_data);

    free(read_data); // liberar memoria

    return 0;
}
