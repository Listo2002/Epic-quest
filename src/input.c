#include "input.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int input_read_line(char *buffer, size_t size)
{
    if (buffer == NULL || size == 0) {
        return 0;
    }
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return 0;
    }
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
        if (len > 1 && buffer[len - 2] == '\r') {
            buffer[len - 2] = '\0';
        }
    } else {
        /* Línea más larga que el buffer: descartar hasta el salto. */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
            /* descartar */
        }
    }
    return 1;
}

char *input_trim(char *text)
{
    if (text == NULL) {
        return text;
    }
    while (*text != '\0' && isspace((unsigned char)*text)) {
        text++;
    }
    size_t len = strlen(text);
    while (len > 0 && isspace((unsigned char)text[len - 1])) {
        text[--len] = '\0';
    }
    return text;
}

int input_read_int(const char *prompt, int min, int max)
{
    char line[128];
    for (;;) {
        fputs(prompt, stdout);
        fflush(stdout);
        if (!input_read_line(line, sizeof(line))) {
            return -1;
        }
        char *text = input_trim(line);
        if (*text == '\0') {
            puts("Escribe un número, por favor.");
            continue;
        }
        char *end = NULL;
        long value = strtol(text, &end, 10);
        if (end == text || *input_trim(end) != '\0' || value < min || value > max) {
            printf("Opción no válida: introduce un número entre %d y %d.\n", min, max);
            continue;
        }
        return (int)value;
    }
}
