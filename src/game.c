#include "game.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "input.h"
#include "story.h"

#define EQ_VERSION "2.0.0"

static int g_color = 0;

static const char *c_title(void) { return g_color ? "\033[1;36m" : ""; }
static const char *c_good(void)  { return g_color ? "\033[1;32m" : ""; }
static const char *c_bad(void)   { return g_color ? "\033[1;31m" : ""; }
static const char *c_dim(void)   { return g_color ? "\033[2m" : ""; }
static const char *c_off(void)   { return g_color ? "\033[0m" : ""; }

static void print_banner(void)
{
    printf("%s", c_title());
    puts("==================================================");
    puts("                    EPIC QUEST");
    puts("        Una aventura de acertijos en C");
    puts("==================================================");
    printf("%s", c_off());
}

static void print_help_commands(void)
{
    puts("Comandos durante un acertijo:");
    puts("  pista       Compra una pista con monedas");
    puts("  tienda      Compra la solución (cuesta más monedas)");
    puts("  inventario  Muestra tus objetos");
    puts("  estado      Vidas, monedas y puntuación");
    puts("  guardar     Guarda la partida");
    puts("  pausa       Pausa hasta pulsar Enter");
    puts("  ayuda       Muestra esta ayuda");
    puts("  salir       Termina la partida");
    puts("Cualquier otra cosa se toma como tu respuesta.");
}

static void print_status(const GameState *state, const Story *story)
{
    printf("%s%s (%s) · Prueba %d/%d · Vidas: %d · Monedas: %d · "
           "Puntos: %d%s\n",
           c_dim(), state->player, state->character,
           state->scene + 1, story->scene_count,
           state->lives, state->coins, state->score, c_off());
}

static void print_inventory(const GameState *state)
{
    if (state->item_count == 0) {
        puts("Tu inventario está vacío.");
        return;
    }
    puts("Inventario:");
    for (int i = 0; i < state->item_count; i++) {
        printf("  - %s\n", state->inventory[i]);
    }
}

static int hint_cost(const GameState *state)
{
    return state->difficulty; /* 1, 2 o 3 monedas según dificultad */
}

static int solution_cost(const GameState *state)
{
    return hint_cost(state) + 2;
}

/* Busca data/historiaN.txt en el directorio actual, junto al
 * ejecutable, en el directorio padre o en $EPIC_QUEST_DATA. */
static int find_story_path(int story_id, const char *argv0,
                           char *out, size_t size)
{
    char candidate[1024];
    const char *env = getenv("EPIC_QUEST_DATA");
    if (env != NULL && env[0] != '\0') {
        snprintf(candidate, sizeof(candidate), "%s/historia%d.txt", env, story_id);
        FILE *probe = fopen(candidate, "r");
        if (probe != NULL) {
            fclose(probe);
            snprintf(out, size, "%s", candidate);
            return 1;
        }
    }

    const char *relative[] = {"data", "../data", "."};
    for (size_t i = 0; i < sizeof(relative) / sizeof(relative[0]); i++) {
        snprintf(candidate, sizeof(candidate), "%s/historia%d.txt",
                 relative[i], story_id);
        FILE *probe = fopen(candidate, "r");
        if (probe != NULL) {
            fclose(probe);
            snprintf(out, size, "%s", candidate);
            return 1;
        }
    }

    if (argv0 != NULL) {
        const char *slash = strrchr(argv0, '/');
        if (slash != NULL) {
            size_t dir_len = (size_t)(slash - argv0);
            const char *suffixes[] = {"/data", "/../data"};
            for (size_t i = 0; i < 2; i++) {
                if (dir_len + 32 >= sizeof(candidate)) {
                    continue;
                }
                memcpy(candidate, argv0, dir_len);
                snprintf(candidate + dir_len, sizeof(candidate) - dir_len,
                         "%s/historia%d.txt", suffixes[i], story_id);
                FILE *probe = fopen(candidate, "r");
                if (probe != NULL) {
                    fclose(probe);
                    snprintf(out, size, "%s", candidate);
                    return 1;
                }
            }
        }
    }
    return 0;
}

static void setup_new_game(GameState *state)
{
    static const char *characters[] = {
        "Caballero", "Hada", "Sabio", "Juglar", "Nigromante"
    };
    memset(state, 0, sizeof(*state));

    char line[256];
    for (;;) {
        fputs("Bienvenido, jugador. ¿Cómo te llamas? ", stdout);
        fflush(stdout);
        if (!input_read_line(line, sizeof(line))) {
            snprintf(state->player, sizeof(state->player), "Jugador");
            break;
        }
        char *name = input_trim(line);
        if (*name != '\0') {
            snprintf(state->player, sizeof(state->player), "%s", name);
            break;
        }
        puts("El nombre no puede estar vacío.");
    }

    printf("\n%s, elige tu personaje:\n", state->player);
    puts("  1) Caballero   Símbolo de poder y gloria");
    puts("  2) Hada        Protectora de bosques y manantiales");
    puts("  3) Sabio       Referente de intelectuales y líderes");
    puts("  4) Juglar      Deleita los oídos de todos con sus historias");
    puts("  5) Nigromante  Magia arcana, aunque frágil (modo difícil)");
    puts("  6) Personal    Escribe tu propio personaje");
    int choice = input_read_int("Personaje (1-6): ", 1, 6);
    if (choice >= 1 && choice <= 5) {
        snprintf(state->character, sizeof(state->character), "%s",
                 characters[choice - 1]);
    } else if (choice == 6) {
        fputs("Nombre de tu personaje: ", stdout);
        fflush(stdout);
        if (input_read_line(line, sizeof(line)) &&
            *input_trim(line) != '\0') {
            snprintf(state->character, sizeof(state->character), "%s",
                     input_trim(line));
        } else {
            snprintf(state->character, sizeof(state->character), "Aventurero");
        }
    } else {
        snprintf(state->character, sizeof(state->character), "Caballero");
    }

    puts("\nElige historia:");
    puts("  1) La caída de Roma   Lleva un mensaje a Roma atravesando los Pirineos");
    puts("  2) Disharmony         Escapa de una megalópolis distópica");
    state->story_id = input_read_int("Historia (1-2): ", 1, 2);
    if (state->story_id < 0) {
        state->story_id = 1;
    }

    puts("\nElige dificultad:");
    puts("  1) Fácil    7 vidas, 12 monedas, pistas baratas");
    puts("  2) Normal   5 vidas, 10 monedas");
    puts("  3) Difícil  3 vidas, 6 monedas, pistas caras");
    state->difficulty = input_read_int("Dificultad (1-3): ", 1, 3);
    if (state->difficulty < 0) {
        state->difficulty = 2;
    }

    switch (state->difficulty) {
    case 1: state->lives = 7; state->coins = 12; break;
    case 3: state->lives = 3; state->coins = 6;  break;
    default: state->lives = 5; state->coins = 10; break;
    }
    state->scene = 0;
    state->score = 0;
}

enum SceneResult { SCENE_SOLVED, SCENE_DEAD, SCENE_QUIT, SCENE_EOF };

static enum SceneResult play_scene(GameState *state, const Story *story,
                                   time_t started)
{
    const Scene *scene = &story->scenes[state->scene];
    printf("\n%s--- Prueba %d de %d ---%s\n",
           c_title(), state->scene + 1, story->scene_count, c_off());
    if (scene->intro != NULL) {
        puts(scene->intro);
    }
    print_status(state, story);

    char line[512];
    for (;;) {
        fputs("\nTu respuesta (o un comando, 'ayuda'): ", stdout);
        fflush(stdout);
        if (!input_read_line(line, sizeof(line))) {
            puts("\nFin de la entrada. Partida interrumpida.");
            return SCENE_EOF;
        }
        char *answer = input_trim(line);
        if (*answer == '\0') {
            puts("Escribe una respuesta o un comando.");
            continue;
        }

        if (strcmp(answer, "ayuda") == 0) {
            print_help_commands();
            continue;
        }
        if (strcmp(answer, "estado") == 0) {
            print_status(state, story);
            continue;
        }
        if (strcmp(answer, "inventario") == 0) {
            print_inventory(state);
            continue;
        }
        if (strcmp(answer, "pausa") == 0) {
            fputs("Pausa. Pulsa Enter para continuar...", stdout);
            fflush(stdout);
            if (!input_read_line(line, sizeof(line))) {
                return SCENE_EOF;
            }
            continue;
        }
        if (strcmp(answer, "guardar") == 0) {
            state->elapsed_seconds += (long)difftime(time(NULL), started);
            if (save_write(state, EQ_SAVE_FILE)) {
                printf("Partida guardada en %s.\n", EQ_SAVE_FILE);
            } else {
                puts("No se pudo guardar la partida.");
            }
            continue;
        }
        if (strcmp(answer, "salir") == 0) {
            return SCENE_QUIT;
        }
        if (strcmp(answer, "pista") == 0) {
            int cost = hint_cost(state);
            if (state->coins < cost) {
                printf("Necesitas %d monedas para una pista y tienes %d.\n",
                       cost, state->coins);
                continue;
            }
            state->coins -= cost;
            state->hints_used++;
            state->score -= 25;
            if (state->score < 0) {
                state->score = 0;
            }
            printf("Pista (-%d monedas): %s\n", cost,
                   scene->hint != NULL ? scene->hint : "Piensa con calma.");
            continue;
        }
        if (strcmp(answer, "tienda") == 0) {
            int cost = solution_cost(state);
            if (state->coins < cost) {
                printf("La solución cuesta %d monedas y tienes %d.\n",
                       cost, state->coins);
                continue;
            }
            state->coins -= cost;
            state->hints_used++;
            printf("Solución comprada (-%d monedas): %s\n", cost,
                   scene->answer_count > 0 ? scene->answers[0] : "?");
            puts("Escríbela como respuesta para avanzar.");
            continue;
        }

        state->attempts++;
        if (story_answer_matches(scene, answer)) {
            int gained = 100 + state->difficulty * 10;
            state->score += gained;
            state->coins += 1;
            printf("%s¡Correcto! +%d puntos y +1 moneda.%s\n",
                   c_good(), gained, c_off());
            if (scene->success != NULL) {
                puts(scene->success);
            }
            if (scene->item != NULL && state->item_count < EQ_MAX_ITEMS) {
                snprintf(state->inventory[state->item_count],
                         sizeof(state->inventory[0]), "%s", scene->item);
                state->item_count++;
                printf("Objeto conseguido: %s\n", scene->item);
            }
            return SCENE_SOLVED;
        }

        state->lives--;
        state->score -= 10;
        if (state->score < 0) {
            state->score = 0;
        }
        printf("%sIncorrecto. Te quedan %d vidas.%s\n",
               c_bad(), state->lives, c_off());
        if (state->lives <= 0) {
            return SCENE_DEAD;
        }
    }
}

static void print_summary(const GameState *state, const Story *story,
                          int won, long total_seconds)
{
    printf("\n%s================ RESUMEN ================%s\n",
           c_title(), c_off());
    printf("Jugador: %s (%s)\n", state->player, state->character);
    printf("Historia: %s\n", story->title != NULL ? story->title : "");
    printf("Resultado: %s\n", won ? "¡Victoria!" : "Fin de la aventura");
    printf("Pruebas superadas: %d/%d\n",
           won ? story->scene_count : state->scene, story->scene_count);
    printf("Puntuación: %d\n", state->score);
    printf("Intentos: %d · Pistas usadas: %d\n",
           state->attempts, state->hints_used);
    printf("Vidas restantes: %d · Monedas: %d\n", state->lives, state->coins);
    printf("Tiempo: %ld min %02ld s\n",
           total_seconds / 60, total_seconds % 60);
    print_inventory(state);
}

static int play_story(GameState *state, const char *argv0)
{
    char path[1024];
    if (!find_story_path(state->story_id, argv0, path, sizeof(path))) {
        fprintf(stderr,
                "Error: no encuentro data/historia%d.txt. "
                "Ejecuta el juego desde la raíz del proyecto o define "
                "EPIC_QUEST_DATA.\n", state->story_id);
        return 1;
    }
    Story story;
    if (!story_load(path, &story)) {
        fprintf(stderr, "Error: no se pudo cargar la historia %s.\n", path);
        return 1;
    }
    if (state->scene >= story.scene_count) {
        state->scene = 0;
    }

    printf("\n%s%s%s\n", c_title(),
           story.title != NULL ? story.title : "Epic Quest", c_off());
    if (state->scene == 0 && story.prologue != NULL) {
        puts(story.prologue);
    }

    time_t started = time(NULL);
    int won = 0;
    int quit = 0;
    while (state->scene < story.scene_count && state->lives > 0) {
        enum SceneResult result = play_scene(state, &story, started);
        if (result == SCENE_SOLVED) {
            state->scene++;
        } else if (result == SCENE_DEAD) {
            break;
        } else {
            quit = 1;
            break;
        }
    }
    if (!quit && state->scene >= story.scene_count) {
        won = 1;
        if (story.ending != NULL) {
            printf("\n%s\n", story.ending);
        }
    } else if (!quit && state->lives <= 0) {
        printf("\n%sGAME OVER, %s.%s\n", c_bad(), state->player, c_off());
    }

    long total = state->elapsed_seconds +
                 (long)difftime(time(NULL), started);
    print_summary(state, &story, won, total);
    story_free(&story);
    return 0;
}

int game_run(int use_color, const char *argv0)
{
    g_color = use_color;
    print_banner();

    for (;;) {
        puts("\nMenú principal:");
        puts("  1) Nueva partida");
        puts("  2) Cargar partida guardada");
        puts("  3) Instrucciones");
        puts("  4) Salir");
        int choice = input_read_int("Opción (1-4): ", 1, 4);
        if (choice < 0 || choice == 4) {
            puts("¡Hasta la próxima aventura!");
            return 0;
        }
        if (choice == 3) {
            puts("\nResuelve los acertijos para avanzar en la historia.");
            puts("Fallar cuesta una vida. Las monedas compran pistas o la");
            puts("solución en la tienda. Acertar da puntos y una moneda.");
            print_help_commands();
            continue;
        }

        GameState state;
        if (choice == 2) {
            if (!save_read(&state, EQ_SAVE_FILE)) {
                printf("No hay partida guardada en %s.\n", EQ_SAVE_FILE);
                continue;
            }
            printf("Partida cargada: %s, prueba %d.\n",
                   state.player, state.scene + 1);
        } else {
            setup_new_game(&state);
        }

        int rc = play_story(&state, argv0);
        if (rc != 0) {
            return rc;
        }

        char line[64];
        fputs("\n¿Jugar otra vez? (s/n): ", stdout);
        fflush(stdout);
        if (!input_read_line(line, sizeof(line))) {
            return 0;
        }
        char *again = input_trim(line);
        if (again[0] != 's' && again[0] != 'S') {
            puts("¡Hasta la próxima aventura!");
            return 0;
        }
    }
}
