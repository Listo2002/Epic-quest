#include "game.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int save_write(const GameState *state, const char *path)
{
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        return 0;
    }
    fprintf(file, "version=1\n");
    fprintf(file, "player=%s\n", state->player);
    fprintf(file, "character=%s\n", state->character);
    fprintf(file, "story=%d\n", state->story_id);
    fprintf(file, "difficulty=%d\n", state->difficulty);
    fprintf(file, "scene=%d\n", state->scene);
    fprintf(file, "lives=%d\n", state->lives);
    fprintf(file, "coins=%d\n", state->coins);
    fprintf(file, "score=%d\n", state->score);
    fprintf(file, "attempts=%d\n", state->attempts);
    fprintf(file, "hints=%d\n", state->hints_used);
    fprintf(file, "elapsed=%ld\n", state->elapsed_seconds);
    for (int i = 0; i < state->item_count; i++) {
        fprintf(file, "item=%s\n", state->inventory[i]);
    }
    return fclose(file) == 0;
}

static void copy_value(char *dest, size_t size, const char *value)
{
    size_t len = strlen(value);
    if (len >= size) {
        len = size - 1;
    }
    memcpy(dest, value, len);
    dest[len] = '\0';
}

int save_read(GameState *state, const char *path)
{
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return 0;
    }
    memset(state, 0, sizeof(*state));
    state->story_id = 1;
    state->difficulty = 2;
    state->lives = 5;

    char line[256];
    while (fgets(line, sizeof(line), file) != NULL) {
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }
        char *eq = strchr(line, '=');
        if (eq == NULL) {
            continue;
        }
        *eq = '\0';
        const char *key = line;
        const char *value = eq + 1;

        if (strcmp(key, "player") == 0) {
            copy_value(state->player, sizeof(state->player), value);
        } else if (strcmp(key, "character") == 0) {
            copy_value(state->character, sizeof(state->character), value);
        } else if (strcmp(key, "story") == 0) {
            state->story_id = atoi(value);
        } else if (strcmp(key, "difficulty") == 0) {
            state->difficulty = atoi(value);
        } else if (strcmp(key, "scene") == 0) {
            state->scene = atoi(value);
        } else if (strcmp(key, "lives") == 0) {
            state->lives = atoi(value);
        } else if (strcmp(key, "coins") == 0) {
            state->coins = atoi(value);
        } else if (strcmp(key, "score") == 0) {
            state->score = atoi(value);
        } else if (strcmp(key, "attempts") == 0) {
            state->attempts = atoi(value);
        } else if (strcmp(key, "hints") == 0) {
            state->hints_used = atoi(value);
        } else if (strcmp(key, "elapsed") == 0) {
            state->elapsed_seconds = strtol(value, NULL, 10);
        } else if (strcmp(key, "item") == 0 &&
                   state->item_count < EQ_MAX_ITEMS) {
            copy_value(state->inventory[state->item_count],
                       sizeof(state->inventory[0]), value);
            state->item_count++;
        }
    }
    fclose(file);

    /* Validación mínima para no cargar partidas corruptas. */
    if (state->story_id < 1 || state->story_id > 2 ||
        state->difficulty < 1 || state->difficulty > 3 ||
        state->scene < 0 || state->lives < 0) {
        return 0;
    }
    if (state->player[0] == '\0') {
        copy_value(state->player, sizeof(state->player), "Jugador");
    }
    if (state->character[0] == '\0') {
        copy_value(state->character, sizeof(state->character), "Caballero");
    }
    return 1;
}
