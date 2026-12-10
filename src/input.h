#ifndef EPIC_QUEST_INPUT_H
#define EPIC_QUEST_INPUT_H

#include <stddef.h>

/* Lee una línea completa de stdin sin el salto de línea final.
 * Devuelve 1 si leyó algo (aunque sea vacío) y 0 en EOF/error.
 * Si la línea es más larga que el buffer, descarta el resto. */
int input_read_line(char *buffer, size_t size);

/* Muestra prompt y lee un entero entre min y max, repitiendo ante
 * entradas inválidas. Devuelve el valor o -1 en EOF. */
int input_read_int(const char *prompt, int min, int max);

/* Recorta espacios al principio y al final, in situ. */
char *input_trim(char *text);

#endif
