#define _POSIX_C_SOURCE 200809L /* isatty */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "game.h"

#define EQ_VERSION "2.0.0"

static void print_usage(const char *argv0)
{
    printf("Uso: %s [--no-color] [--help] [--version]\n", argv0);
    puts("  --no-color  Desactiva los colores ANSI");
    puts("  --help      Muestra esta ayuda");
    puts("  --version   Muestra la versión");
    puts("También se respeta la variable de entorno NO_COLOR.");
    puts("Datos: data/historia1.txt y data/historia2.txt "
         "(o $EPIC_QUEST_DATA).");
}

int main(int argc, char **argv)
{
    int use_color = isatty(STDOUT_FILENO) && getenv("NO_COLOR") == NULL;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            print_usage(argv[0]);
            return 0;
        }
        if (strcmp(argv[i], "--version") == 0) {
            printf("Epic Quest %s\n", EQ_VERSION);
            return 0;
        }
        if (strcmp(argv[i], "--no-color") == 0) {
            use_color = 0;
            continue;
        }
        fprintf(stderr, "Opción desconocida: %s\n", argv[i]);
        print_usage(argv[0]);
        return 2;
    }

    return game_run(use_color, argv[0]);
}
