#define _POSIX_C_SOURCE 200809L /* strtok_r */

#include "story.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *xstrdup(const char *text)
{
    size_t len = strlen(text) + 1;
    char *copy = malloc(len);
    if (copy != NULL) {
        memcpy(copy, text, len);
    }
    return copy;
}

/* Añade una línea a un texto dinámico, separando con '\n'. */
static int append_line(char **target, const char *line)
{
    size_t old_len = (*target != NULL) ? strlen(*target) : 0;
    size_t line_len = strlen(line);
    char *grown = realloc(*target, old_len + line_len + 2);
    if (grown == NULL) {
        return 0;
    }
    *target = grown;
    if (old_len > 0) {
        (*target)[old_len++] = '\n';
    }
    memcpy(*target + old_len, line, line_len + 1);
    return 1;
}

static int scene_add_answer(Scene *scene, const char *answer)
{
    char **grown = realloc(scene->answers,
                           sizeof(char *) * (size_t)(scene->answer_count + 1));
    if (grown == NULL) {
        return 0;
    }
    scene->answers = grown;
    scene->answers[scene->answer_count] = xstrdup(answer);
    if (scene->answers[scene->answer_count] == NULL) {
        return 0;
    }
    scene->answer_count++;
    return 1;
}

static Scene *story_new_scene(Story *story)
{
    Scene *grown = realloc(story->scenes,
                           sizeof(Scene) * (size_t)(story->scene_count + 1));
    if (grown == NULL) {
        return NULL;
    }
    story->scenes = grown;
    Scene *scene = &story->scenes[story->scene_count++];
    memset(scene, 0, sizeof(*scene));
    return scene;
}

enum Section { SEC_NONE, SEC_TITLE, SEC_PROLOGUE, SEC_INTRO, SEC_ANSWER,
               SEC_HINT, SEC_ITEM, SEC_SUCCESS, SEC_ENDING };

int story_load(const char *path, Story *story)
{
    memset(story, 0, sizeof(*story));
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return 0;
    }

    enum Section section = SEC_NONE;
    Scene *scene = NULL;
    char line[2048];
    int ok = 1;

    while (ok && fgets(line, sizeof(line), file) != NULL) {
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }

        if (line[0] == '@') {
            if (strcmp(line, "@TITULO") == 0) {
                section = SEC_TITLE;
            } else if (strcmp(line, "@PROLOGO") == 0) {
                section = SEC_PROLOGUE;
            } else if (strncmp(line, "@PRUEBA", 7) == 0) {
                scene = story_new_scene(story);
                if (scene == NULL) {
                    ok = 0;
                }
                section = SEC_INTRO;
            } else if (strcmp(line, "@RESPUESTA") == 0) {
                section = SEC_ANSWER;
            } else if (strcmp(line, "@PISTA") == 0) {
                section = SEC_HINT;
            } else if (strcmp(line, "@OBJETO") == 0) {
                section = SEC_ITEM;
            } else if (strcmp(line, "@EXITO") == 0) {
                section = SEC_SUCCESS;
            } else if (strcmp(line, "@FINAL") == 0) {
                section = SEC_ENDING;
            } else {
                section = SEC_NONE; /* marcador desconocido: ignorar */
            }
            continue;
        }

        if (line[0] == '#' && section == SEC_NONE) {
            continue; /* comentario */
        }

        switch (section) {
        case SEC_TITLE:
            ok = append_line(&story->title, line);
            break;
        case SEC_PROLOGUE:
            ok = append_line(&story->prologue, line);
            break;
        case SEC_ENDING:
            ok = append_line(&story->ending, line);
            break;
        case SEC_INTRO:
            if (scene != NULL) {
                ok = append_line(&scene->intro, line);
            }
            break;
        case SEC_SUCCESS:
            if (scene != NULL) {
                ok = append_line(&scene->success, line);
            }
            break;
        case SEC_HINT:
            if (scene != NULL) {
                ok = append_line(&scene->hint, line);
            }
            break;
        case SEC_ITEM:
            if (scene != NULL && line[0] != '\0') {
                free(scene->item);
                scene->item = xstrdup(line);
                ok = scene->item != NULL;
            }
            break;
        case SEC_ANSWER:
            if (scene != NULL && line[0] != '\0') {
                /* Varias respuestas aceptadas separadas por '|' */
                char *copy = xstrdup(line);
                if (copy == NULL) {
                    ok = 0;
                    break;
                }
                char *save = NULL;
                for (char *token = strtok_r(copy, "|", &save);
                     token != NULL && ok;
                     token = strtok_r(NULL, "|", &save)) {
                    while (*token == ' ') {
                        token++;
                    }
                    ok = scene_add_answer(scene, token);
                }
                free(copy);
            }
            break;
        case SEC_NONE:
            break;
        }
    }

    fclose(file);
    if (!ok || story->scene_count == 0) {
        story_free(story);
        return 0;
    }
    return 1;
}

void story_free(Story *story)
{
    if (story == NULL) {
        return;
    }
    free(story->title);
    free(story->prologue);
    free(story->ending);
    for (int i = 0; i < story->scene_count; i++) {
        Scene *scene = &story->scenes[i];
        free(scene->intro);
        free(scene->success);
        free(scene->hint);
        free(scene->item);
        for (int j = 0; j < scene->answer_count; j++) {
            free(scene->answers[j]);
        }
        free(scene->answers);
    }
    free(story->scenes);
    memset(story, 0, sizeof(*story));
}

/* Normaliza para comparar: minúsculas, sin acentos (UTF-8 C3 xx),
 * y descarta todo lo que no sea letra o dígito. */
static void normalize(const char *input, char *output, size_t size)
{
    size_t out = 0;
    const unsigned char *p = (const unsigned char *)input;
    while (*p != '\0' && out + 1 < size) {
        unsigned char c = *p;
        if (c == 0xC3 && p[1] != '\0') {
            unsigned char second = p[1];
            char folded = '\0';
            if ((second >= 0xA0 && second <= 0xA5) || (second >= 0x80 && second <= 0x85)) {
                folded = 'a';
            } else if ((second >= 0xA8 && second <= 0xAB) || (second >= 0x88 && second <= 0x8B)) {
                folded = 'e';
            } else if ((second >= 0xAC && second <= 0xAF) || (second >= 0x8C && second <= 0x8F)) {
                folded = 'i';
            } else if ((second >= 0xB2 && second <= 0xB6) || (second >= 0x92 && second <= 0x96)) {
                folded = 'o';
            } else if ((second >= 0xB9 && second <= 0xBC) || (second >= 0x99 && second <= 0x9C)) {
                folded = 'u';
            } else if (second == 0xB1 || second == 0x91) {
                folded = 'n';
            } else if (second == 0xA7 || second == 0x87) {
                folded = 'c';
            }
            if (folded != '\0') {
                output[out++] = folded;
            }
            p += 2;
            continue;
        }
        if (c < 0x80 && isalnum(c)) {
            output[out++] = (char)tolower(c);
        }
        p++;
    }
    output[out] = '\0';
}

int story_answer_matches(const Scene *scene, const char *input)
{
    char given[512];
    normalize(input, given, sizeof(given));
    if (given[0] == '\0') {
        return 0;
    }
    for (int i = 0; i < scene->answer_count; i++) {
        char expected[512];
        normalize(scene->answers[i], expected, sizeof(expected));
        if (strcmp(given, expected) == 0) {
            return 1;
        }
    }
    return 0;
}
